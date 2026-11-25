#include "geomaris/geomaris_vector_clamp_mag3_q.h"
#include <stddef.h>

static uint64_t isqrt_u64(uint64_t value)
{
    uint64_t result = 0u, bit = UINT64_C(1) << 62;
    while (bit > value) bit >>= 2;
    while (bit != 0u) {
        if (value >= result + bit) { value -= result + bit; result = (result >> 1) + bit; }
        else result >>= 1;
        bit >>= 2;
    }
    return result;
}

bool geomaris_vector_clamp_mag3_q(const int16_t input_q15[3], int16_t max_magnitude_q15, int16_t output_q15[3])
{
    int32_t v[3];
    int16_t result[3];
    uint64_t norm2 = 0u, root, denominator, cap2;
    unsigned i;
    if (input_q15 == NULL || output_q15 == NULL || max_magnitude_q15 < 0) return false;
    for (i = 0u; i < 3u; ++i) {
        v[i] = input_q15[i];
        norm2 += (uint64_t)(v[i] * v[i]);
    }
    cap2 = (uint64_t)(uint16_t)max_magnitude_q15 * (uint16_t)max_magnitude_q15;
    if (norm2 <= cap2) {
        for (i = 0u; i < 3u; ++i) result[i] = (int16_t)v[i];
    } else {
        root = isqrt_u64(norm2);
        denominator = root * root == norm2 ? root : root + 1u;
        for (i = 0u; i < 3u; ++i) {
            const uint32_t magnitude = v[i] < 0 ? (uint32_t)-v[i] : (uint32_t)v[i];
            const uint32_t scaled = (uint32_t)(((uint64_t)magnitude * (uint16_t)max_magnitude_q15) / denominator);
            result[i] = v[i] < 0 ? (int16_t)-(int32_t)scaled : (int16_t)scaled;
        }
    }
    for (i = 0u; i < 3u; ++i) output_q15[i] = result[i];
    return true;
}
