#include "geomaris/geomaris_matrix2_solve_q.h"
#include <limits.h>
#include <stddef.h>

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-value) : (uint64_t)value;
}

static bool round_ratio_i64(int64_t numerator, int64_t denominator, int32_t *result)
{
    const bool negative = (numerator < 0) != (denominator < 0);
    const uint64_t n = magnitude_i64(numerator);
    const uint64_t d = magnitude_i64(denominator);
    uint64_t quotient, remainder;
    if (d == 0u || result == NULL) return false;
    quotient = n / d;
    remainder = n % d;
    if (remainder > d - remainder ||
        (remainder == d - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    if ((!negative && quotient > (uint64_t)INT32_MAX) ||
        (negative && quotient > (uint64_t)INT32_MAX + 1u)) return false;
    if (negative) {
        *result = quotient == (uint64_t)INT32_MAX + 1u
                      ? INT32_MIN : -(int32_t)quotient;
    } else {
        *result = (int32_t)quotient;
    }
    return true;
}

static bool is_q15_input(int32_t value)
{
    return value >= -32768 && value <= 32767;
}

bool geomaris_matrix2_solve_q(const geomaris_matrix2_q *matrix,
                        int32_t rhs_x_q15, int32_t rhs_y_q15,
                        int32_t *solution_x_q15, int32_t *solution_y_q15)
{
    int64_t a, b, c, d;
    int64_t determinant, numerator_x, numerator_y;
    int32_t x, y;
    if (matrix == NULL || solution_x_q15 == NULL || solution_y_q15 == NULL ||
        !is_q15_input(rhs_x_q15) || !is_q15_input(rhs_y_q15)) return false;
    if (solution_x_q15 == solution_y_q15) return false;
    a = matrix->element[0]; b = matrix->element[1];
    c = matrix->element[2]; d = matrix->element[3];
    if (!is_q15_input((int32_t)a) || !is_q15_input((int32_t)b) ||
        !is_q15_input((int32_t)c) || !is_q15_input((int32_t)d)) return false;
    determinant = a * d - b * c;
    if (determinant == 0) return false;
    numerator_x = (d * rhs_x_q15 - b * rhs_y_q15) * INT64_C(32768);
    numerator_y = (a * rhs_y_q15 - c * rhs_x_q15) * INT64_C(32768);
    if (!round_ratio_i64(numerator_x, determinant, &x) ||
        !round_ratio_i64(numerator_y, determinant, &y)) return false;
    *solution_x_q15 = x;
    *solution_y_q15 = y;
    return true;
}
