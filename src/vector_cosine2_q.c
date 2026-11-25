#include "geomaris/geomaris_vector_cosine2_q.h"
#include <stddef.h>

static uint64_t isqrt_u64(uint64_t value)
{
    uint64_t result = 0u, bit = UINT64_C(1) << 62;
    while (bit > value) bit >>= 2;
    while (bit != 0u) {
        if (value >= result + bit) {
            value -= result + bit;
            result = (result >> 1) + bit;
        } else {
            result >>= 1;
        }
        bit >>= 2;
    }
    return result;
}

static uint64_t round_even_u64(uint64_t numerator, uint64_t denominator)
{
    uint64_t quotient = numerator / denominator;
    const uint64_t remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u)) ++quotient;
    return quotient;
}

bool geomaris_vector_cosine2_q(const int16_t a_q15[2], const int16_t b_q15[2],
                         int16_t *cosine_q15)
{
    int64_t dot, numerator;
    uint64_t norm_a, norm_b, product, scaled_product, denominator, magnitude, rounded;
    unsigned bit_count = 0u, shift;
    if (a_q15 == NULL || b_q15 == NULL || cosine_q15 == NULL) return false;
    if ((a_q15[0] == 0 && a_q15[1] == 0) || (b_q15[0] == 0 && b_q15[1] == 0)) return false;
    dot = (int64_t)a_q15[0] * b_q15[0] + (int64_t)a_q15[1] * b_q15[1];
    norm_a = (uint64_t)((int32_t)a_q15[0] * a_q15[0]) +
             (uint64_t)((int32_t)a_q15[1] * a_q15[1]);
    norm_b = (uint64_t)((int32_t)b_q15[0] * b_q15[0]) +
             (uint64_t)((int32_t)b_q15[1] * b_q15[1]);
    product = norm_a * norm_b;
    {
        uint64_t scan = product;
        while (scan != 0u) { ++bit_count; scan >>= 1; }
    }
    shift = (64u - bit_count) / 2u;
    scaled_product = product << (2u * shift);
    denominator = isqrt_u64(scaled_product);
    numerator = dot * (INT64_C(1) << shift) * INT64_C(32768);
    magnitude = numerator < 0 ? (uint64_t)(-numerator) : (uint64_t)numerator;
    rounded = round_even_u64(magnitude, denominator);
    if (numerator < 0) {
        *cosine_q15 = rounded >= UINT64_C(32768) ? INT16_MIN : (int16_t)-(int32_t)rounded;
    } else {
        *cosine_q15 = rounded >= UINT64_C(32767) ? INT16_MAX : (int16_t)rounded;
    }
    return true;
}
