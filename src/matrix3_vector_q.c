#include "geomaris/geomaris_matrix3_vector_q.h"
#include <stddef.h>

static int64_t round_q15_even(int64_t value)
{
    const bool negative = value < 0;
    const uint64_t magnitude = negative ? (uint64_t)(-value) : (uint64_t)value;
    uint64_t quotient = magnitude >> 15;
    const uint64_t remainder = magnitude & UINT64_C(32767);
    if (remainder > UINT64_C(16384) ||
        (remainder == UINT64_C(16384) && (quotient & 1u) != 0u)) ++quotient;
    return negative ? -(int64_t)quotient : (int64_t)quotient;
}

bool geomaris_matrix3_vector_q(const geomaris_matrix3_q15 *matrix,
                         const int16_t vector_q15[3],
                         int32_t result_q15[3])
{
    int32_t temporary[3];
    size_t row, column;
    if (matrix == NULL || vector_q15 == NULL || result_q15 == NULL) return false;
    for (row = 0u; row < 3u; ++row) {
        int64_t sum = 0;
        int64_t rounded;
        for (column = 0u; column < 3u; ++column) {
            sum += (int64_t)matrix->element[row * 3u + column] * vector_q15[column];
        }
        rounded = round_q15_even(sum);
        if (rounded < INT32_MIN || rounded > INT32_MAX) return false;
        temporary[row] = (int32_t)rounded;
    }
    result_q15[0] = temporary[0];
    result_q15[1] = temporary[1];
    result_q15[2] = temporary[2];
    return true;
}
