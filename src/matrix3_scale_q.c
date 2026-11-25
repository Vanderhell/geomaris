#include "geomaris/geomaris_matrix3_scale_q.h"
#include <stddef.h>
#include <limits.h>
#include <stdio.h>

static int64_t scale_one(int16_t value, int32_t factor_q, uint8_t frac_bits)
{
    const int64_t product = (int64_t)value * (int64_t)factor_q;
    const int64_t denominator = INT64_C(1) << frac_bits;
    int64_t quotient = product / denominator;
    const int64_t remainder = product % denominator;
    const uint64_t remainder_magnitude = remainder < 0
        ? (uint64_t)(-remainder) : (uint64_t)remainder;
    const uint64_t twice_remainder = remainder_magnitude * UINT64_C(2);

    if (twice_remainder > (uint64_t)denominator ||
        (twice_remainder == (uint64_t)denominator && quotient % 2 != 0)) {
        quotient += remainder < 0 ? -1 : 1;
    }
    return quotient;
}

bool geomaris_matrix3_scale_q(const geomaris_matrix3_q15 *input, int32_t factor_q,
                        uint8_t frac_bits, geomaris_matrix3_q15 *result)
{
    geomaris_matrix3_q15 temporary;
    size_t i;
    if (input == NULL || result == NULL || frac_bits > 31u) return false;
    for (i = 0u; i < 9u; ++i) {
        const int64_t scaled = scale_one(input->element[i], factor_q, frac_bits);
        if (scaled < INT16_MIN || scaled > INT16_MAX) return false;
        temporary.element[i] = (int16_t)scaled;
    }
    *result = temporary;
    return true;
}
