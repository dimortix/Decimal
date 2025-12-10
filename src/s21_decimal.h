#ifndef SRC_S21_DECIMAL_H_
#define SRC_S21_DECIMAL_H_

#define S21_ARITHMETIC_OK 0
#define S21_ARITHMETIC_BIG 1
#define S21_ARITHMETIC_SMALL 2
#define S21_ARITHMETIC_DIV_BY_ZERO 3
#define S21_ARITHMETIC_BAD_INPUT 4

#include <float.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  int bits[4];
} s21_decimal;

int get_sign(const s21_decimal *value);
void set_sign(s21_decimal *value, int sign);
int get_scale(const s21_decimal *value);
void set_scale(s21_decimal *value, int scale);
void clear_service_bits(s21_decimal *value);
int is_zero(s21_decimal value);
void decimal_zero(s21_decimal *value);
int get_bit(const s21_decimal *value, int bit_position);
void set_bit(s21_decimal *value, int bit_position, int bit_value);
int s21_shift_left(s21_decimal *value);
int s21_shift_right(s21_decimal *value);
int s21_compare_abs(s21_decimal value_1, s21_decimal value_2);
int s21_mul_by_ten(s21_decimal *value);
void s21_normalize(s21_decimal *value_1, s21_decimal *value_2);
int s21_bank_round(s21_decimal value, s21_decimal *result);

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_add_abs(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub_abs(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul_abs(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div_abs(s21_decimal dividend, s21_decimal divisor, s21_decimal *result);
int s21_is_divisor_zero(s21_decimal value);
int s21_check_small_result(s21_decimal value);
void s21_process_multiplication(unsigned long long *temp, int i, int j,
                                unsigned int val1, unsigned int val2);
int s21_process_division_bit(s21_decimal *quotient, s21_decimal remainder,
                             s21_decimal divisor, s21_decimal *result, int bit);
int s21_handle_mul_scale(s21_decimal *result, int scale1, int scale2);
int s21_perform_multiplication(s21_decimal value_1, s21_decimal value_2,
                               s21_decimal *result);
int s21_finalize_division(s21_decimal *result, int result_sign,
                          int result_scale);
int s21_perform_division(s21_decimal value_1, s21_decimal value_2,
                         s21_decimal *result);

int s21_is_less(s21_decimal, s21_decimal);
int s21_is_less_or_equal(s21_decimal, s21_decimal);
int s21_is_greater(s21_decimal, s21_decimal);
int s21_is_greater_or_equal(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);
int s21_is_not_equal(s21_decimal, s21_decimal);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);
#endif
