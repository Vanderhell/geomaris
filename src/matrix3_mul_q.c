#include "geomaris/geomaris_matrix3_mul_q.h"
#include <stddef.h>
#include <stdint.h>

static int64_t round_q15_even(int64_t value)
{
    const bool negative = value < 0;
    const uint64_t magnitude = negative ? (uint64_t)(-value) : (uint64_t)value;
    uint64_t quotient = magnitude >> 15;
    const uint64_t remainder = magnitude & UINT64_C(32767);
    if (remainder > UINT64_C(16384) ||
        (remainder == UINT64_C(16384) && (quotient & UINT64_C(1)) != 0u)) ++quotient;
    return negative ? -(int64_t)quotient : (int64_t)quotient;
}

bool geomaris_matrix3_mul_q(const geomaris_matrix3_q15 *left, const geomaris_matrix3_q15 *right,
                      geomaris_matrix3_q15 *result)
{
    geomaris_matrix3_q15 temporary;
    size_t row, column, k;
    if (left == NULL || right == NULL || result == NULL) return false;
    for (row = 0u; row < 3u; ++row) {
        for (column = 0u; column < 3u; ++column) {
            int64_t sum = 0;
            int64_t rounded;
            for (k = 0u; k < 3u; ++k)
                sum += (int64_t)left->element[row * 3u + k] * right->element[k * 3u + column];
            rounded = round_q15_even(sum);
            if (rounded < INT16_MIN || rounded > INT16_MAX) return false;
            temporary.element[row * 3u + column] = (int16_t)rounded;
        }
    }
    *result = temporary;
    return true;
}
