#include "geomaris/geomaris_matrix2_scale_q.h"
#include <stddef.h>

static int64_t scale_one(int32_t value, int32_t factor_q, uint8_t frac_bits)
{
    const int64_t product = (int64_t)value * (int64_t)factor_q;
    const bool negative = product < 0;
    const uint64_t magnitude = negative ? (uint64_t)(-product) : (uint64_t)product;
    uint64_t quotient = magnitude >> frac_bits;
    if (frac_bits != 0u) {
        const uint64_t mask = (UINT64_C(1) << frac_bits) - 1u;
        const uint64_t remainder = magnitude & mask;
        const uint64_t half = UINT64_C(1) << (frac_bits - 1u);
        if (remainder > half || (remainder == half && (quotient & 1u) != 0u)) {
            ++quotient;
        }
    }
    return negative ? -(int64_t)quotient : (int64_t)quotient;
}

bool geomaris_matrix2_scale_q(const geomaris_matrix2_q *input, int32_t factor_q,
                        uint8_t frac_bits, geomaris_matrix2_q *result)
{
    geomaris_matrix2_q temporary;
    size_t i;
    if (input == NULL || result == NULL || frac_bits > 31u) return false;
    for (i = 0u; i < 4u; ++i) {
        const int64_t scaled = scale_one(input->element[i], factor_q, frac_bits);
        if (scaled < INT32_MIN || scaled > INT32_MAX) return false;
        temporary.element[i] = (int32_t)scaled;
    }
    *result = temporary;
    return true;
}
