#include "s21_decimal.h"

static int cmp_core(s21_decimal a, s21_decimal b) {
  if (is_zero(a) && is_zero(b)) return 0;

  int sa = get_sign(&a);
  int sb = get_sign(&b);

  if (sa != sb) {
    if (is_zero(a)) return sb ? 1 : -1;
    if (is_zero(b)) return sa ? -1 : 1;
    return sa ? -1 : 1;
  }

  s21_normalize(&a, &b);

  int mag = s21_compare_abs(a, b);
  return sa ? -mag : mag;
}

int s21_is_less(s21_decimal a, s21_decimal b) { return cmp_core(a, b) < 0; }
int s21_is_less_or_equal(s21_decimal a, s21_decimal b) {
  return cmp_core(a, b) <= 0;
}
int s21_is_greater(s21_decimal a, s21_decimal b) { return cmp_core(a, b) > 0; }
int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  return cmp_core(a, b) >= 0;
}
int s21_is_equal(s21_decimal a, s21_decimal b) { return cmp_core(a, b) == 0; }
int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  return cmp_core(a, b) != 0;
}
