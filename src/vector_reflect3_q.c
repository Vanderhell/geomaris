#include "geomaris/geomaris_vector_reflect3_q.h"
#include <stddef.h>

static uint64_t round_even_u64(uint64_t numerator, uint64_t denominator)
{
    uint64_t q = numerator / denominator;
    const uint64_t r = numerator % denominator;
    if (r > denominator - r || (r == denominator - r && (q & UINT64_C(1)) != 0u)) ++q;
    return q;
}

bool geomaris_vector_reflect3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3])
{
    int64_t dot = 0;
    int16_t result[3];
    uint64_t norm_b = 0u;
    unsigned i;
    if (a_q15 == NULL || b_q15 == NULL || out_q15 == NULL) return false;
    for (i = 0u; i < 3u; ++i) {
        const int32_t av = a_q15[i], bv = b_q15[i];
        dot += (int64_t)av * bv;
        norm_b += (uint64_t)(bv * bv);
    }
    if (norm_b == 0u) return false;
    for (i = 0u; i < 3u; ++i) {
        const int64_t numerator = (int64_t)a_q15[i] * (int64_t)norm_b - INT64_C(2) * b_q15[i] * dot;
        const uint64_t magnitude = numerator < 0 ? (uint64_t)(-numerator) : (uint64_t)numerator;
        const uint64_t rounded = round_even_u64(magnitude, norm_b);
        if (numerator < 0) {
            if (rounded > UINT64_C(32768)) return false;
            result[i] = rounded == UINT64_C(32768) ? INT16_MIN : (int16_t)-(int32_t)rounded;
        } else {
            if (rounded > UINT64_C(32767)) return false;
            result[i] = (int16_t)rounded;
        }
    }
    for (i = 0u; i < 3u; ++i) out_q15[i] = result[i];
    return true;
}
