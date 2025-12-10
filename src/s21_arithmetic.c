#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int flag = S21_ARITHMETIC_OK;
  int sub = 0;
  if (result == NULL) return S21_ARITHMETIC_BAD_INPUT;

  if (is_zero(value_1))
    *result = value_2;
  else if (is_zero(value_2))
    *result = value_1;
  else {
    s21_normalize(&value_1, &value_2);
    decimal_zero(result);

    int sign1 = get_sign(&value_1);
    int sign2 = get_sign(&value_2);

    if (sign1 == sign2) {
      flag = s21_add_abs(value_1, value_2, result);
      if (flag == S21_ARITHMETIC_OK) {
        set_sign(result, sign1);
      }
    } else {
      int cmp = s21_compare_abs(value_1, value_2);
      if (cmp == 0) {
        decimal_zero(result);
      } else if (cmp > 0) {
        sub = 1;
        flag = s21_sub_abs(value_1, value_2, result);
      } else {
        sub = 2;
        flag = s21_sub_abs(value_2, value_1, result);
      }
    }
    if (flag == S21_ARITHMETIC_OK && sub == 1) {
      set_sign(result, sign1);
    } else if (flag == S21_ARITHMETIC_OK && sub == 2) {
      set_sign(result, sign2);
    }
  }
  if (flag == S21_ARITHMETIC_OK) {
    set_scale(result, get_scale(&value_1));
  }

  return flag;
}

int s21_add_abs(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int flag = S21_ARITHMETIC_OK;
  unsigned long long carry = 0;

  for (int i = 0; i < 3; i++) {
    unsigned long long sum = (unsigned long long)(unsigned int)value_1.bits[i] +
                             (unsigned long long)(unsigned int)value_2.bits[i] +
                             carry;
    result->bits[i] = (int)(sum & 0xFFFFFFFF);
    carry = sum >> 32;
  }

  if (carry) {
    flag = S21_ARITHMETIC_BIG;
  }

  return flag;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int flag = S21_ARITHMETIC_OK;
  int sub = 0;
  if (result == NULL) return S21_ARITHMETIC_BAD_INPUT;

  if (is_zero(value_1)) {
    *result = value_2;
    set_sign(result, !get_sign(&value_2));
  } else if (is_zero(value_2)) {
    *result = value_1;
  } else {
    s21_normalize(&value_1, &value_2);
    decimal_zero(result);

    int sign1 = get_sign(&value_1);
    int sign2 = get_sign(&value_2);

    if (sign1 != sign2) {
      flag = s21_add_abs(value_1, value_2, result);
      if (flag == S21_ARITHMETIC_OK) {
        set_sign(result, sign1);
      }
    } else {
      int cmp = s21_compare_abs(value_1, value_2);
      if (cmp == 0) {
        decimal_zero(result);
      } else if (cmp > 0) {
        sub = 1;
        flag = s21_sub_abs(value_1, value_2, result);
      } else {
        sub = 2;
        flag = s21_sub_abs(value_2, value_1, result);
      }
    }
    if (flag == S21_ARITHMETIC_OK && sub == 1) {
      set_sign(result, sign1);
    } else if (flag == S21_ARITHMETIC_OK && sub == 2) {
      set_sign(result, !sign1);
    }
  }

  if (flag == S21_ARITHMETIC_OK) {
    set_scale(result, get_scale(&value_1));
  }

  return flag;
}

int s21_sub_abs(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int flag = S21_ARITHMETIC_OK;
  long long borrow = 0;

  for (int i = 0; i < 3; i++) {
    long long diff = (long long)(unsigned int)value_1.bits[i] -
                     (long long)(unsigned int)value_2.bits[i] - borrow;
    if (diff < 0) {
      diff += 0x100000000LL;
      borrow = 1;
    } else {
      borrow = 0;
    }
    result->bits[i] = (int)(diff & 0xFFFFFFFF);
  }

  return flag;
}

void s21_process_multiplication(unsigned long long *temp, int i, int j,
                                unsigned int val1, unsigned int val2) {
  unsigned long long product =
      (unsigned long long)val1 * (unsigned long long)val2;
  temp[i + j] += product;
  if (temp[i + j] > 0xFFFFFFFFULL) {
    temp[i + j + 1] += temp[i + j] >> 32;
    temp[i + j] &= 0xFFFFFFFFULL;
  }
}

int s21_mul_abs(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int flag = S21_ARITHMETIC_OK;
  unsigned long long temp[6] = {0};

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      s21_process_multiplication(temp, i, j, (unsigned int)value_1.bits[i],
                                 (unsigned int)value_2.bits[j]);
    }
  }

  if (temp[3] != 0 || temp[4] != 0 || temp[5] != 0) {
    flag = S21_ARITHMETIC_BIG;
  } else {
    result->bits[0] = (int)temp[0];
    result->bits[1] = (int)temp[1];
    result->bits[2] = (int)temp[2];
  }

  return flag;
}

int s21_handle_mul_scale(s21_decimal *result, int scale1, int scale2) {
  int flag = S21_ARITHMETIC_OK;
  int result_scale = scale1 + scale2;

  if (result_scale > 28) {
    s21_decimal temp = *result;
    set_scale(&temp, result_scale);
    flag = s21_bank_round(temp, result);
    result_scale = 0;
  }

  if (flag == S21_ARITHMETIC_OK) {
    set_scale(result, result_scale);
  }

  return flag;
}

int s21_perform_multiplication(s21_decimal value_1, s21_decimal value_2,
                               s21_decimal *result) {
  int sign1 = get_sign(&value_1);
  int sign2 = get_sign(&value_2);
  int result_sign = sign1 ^ sign2;

  int flag = s21_mul_abs(value_1, value_2, result);

  if (flag == S21_ARITHMETIC_OK) {
    int scale1 = get_scale(&value_1);
    int scale2 = get_scale(&value_2);
    flag = s21_handle_mul_scale(result, scale1, scale2);

    if (flag == S21_ARITHMETIC_OK) {
      set_sign(result, result_sign);
    }
  }

  return flag;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int flag = S21_ARITHMETIC_OK;

  if (result == NULL) {
    flag = S21_ARITHMETIC_BAD_INPUT;
  } else {
    decimal_zero(result);

    if (is_zero(value_1) || is_zero(value_2)) {
      decimal_zero(result);
    } else {
      flag = s21_perform_multiplication(value_1, value_2, result);
    }
  }

  return flag;
}

int s21_is_divisor_zero(s21_decimal value) { return is_zero(value); }

int s21_process_division_bit(s21_decimal *quotient, s21_decimal remainder,
                             s21_decimal divisor, s21_decimal *result,
                             int bit) {
  int continue_loop = 1;
  if (s21_shift_left(quotient)) {
    continue_loop = 0;
  } else if (get_bit(&remainder, bit)) {
    set_bit(quotient, 0, 1);
    if (s21_compare_abs(*quotient, divisor) >= 0) {
      s21_sub_abs(*quotient, divisor, quotient);
      set_bit(result, bit, 1);
    }
  }
  return continue_loop;
}

int s21_div_abs(s21_decimal dividend, s21_decimal divisor,
                s21_decimal *result) {
  int flag = S21_ARITHMETIC_OK;
  decimal_zero(result);

  if (s21_compare_abs(dividend, divisor) < 0) {
    return flag;
  }

  s21_decimal temp = divisor;
  s21_decimal counter;
  decimal_zero(&counter);
  counter.bits[0] = 1;

  while (s21_compare_abs(temp, dividend) <= 0) {
    s21_decimal prev_temp = temp;
    s21_decimal prev_counter = counter;

    if (s21_shift_left(&temp) || s21_shift_left(&counter)) {
      temp = prev_temp;
      counter = prev_counter;
      break;
    }
  }

  s21_decimal remainder = dividend;
  while (counter.bits[0] || counter.bits[1] || counter.bits[2]) {
    if (s21_compare_abs(remainder, temp) >= 0) {
      s21_sub_abs(remainder, temp, &remainder);
      s21_add_abs(*result, counter, result);
    }
    s21_shift_right(&temp);
    s21_shift_right(&counter);
  }

  return flag;
}

int s21_check_small_result(s21_decimal value) {
  int scale = get_scale(&value);
  return (scale == 28 && !is_zero(value) && value.bits[2] == 0 &&
          value.bits[1] == 0 && value.bits[0] < 10);
}

int s21_finalize_division(s21_decimal *result, int result_sign,
                          int result_scale) {
  int flag = S21_ARITHMETIC_OK;

  if (result_scale < 0) result_scale = 0;
  if (result_scale > 28) result_scale = 28;

  set_sign(result, result_sign);
  set_scale(result, result_scale);

  if (s21_check_small_result(*result)) {
    flag = S21_ARITHMETIC_SMALL;
    decimal_zero(result);
  }

  return flag;
}

int s21_perform_division(s21_decimal value_1, s21_decimal value_2,
                         s21_decimal *result) {
  int sign1 = get_sign(&value_1);
  int sign2 = get_sign(&value_2);
  int result_sign = sign1 ^ sign2;

  s21_normalize(&value_1, &value_2);

  int flag = s21_div_abs(value_1, value_2, result);

  if (flag == S21_ARITHMETIC_OK) {
    set_sign(result, result_sign);
    set_scale(result, 0);
  }

  return flag;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int flag = S21_ARITHMETIC_OK;

  if (result == NULL) {
    flag = S21_ARITHMETIC_BAD_INPUT;
  } else if (s21_is_divisor_zero(value_2)) {
    flag = S21_ARITHMETIC_DIV_BY_ZERO;
  } else {
    decimal_zero(result);

    if (is_zero(value_1)) {
      decimal_zero(result);
    } else {
      flag = s21_perform_division(value_1, value_2, result);
    }
  }

  return flag;
}
