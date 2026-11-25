#include "geomaris/geomaris_vector_angle3_q.h"
#include <stddef.h>

static const int64_t atan_turns_q31[31] = {
    INT64_C(268435456),INT64_C(158466703),INT64_C(83729454),INT64_C(42502378),INT64_C(21333666),
    INT64_C(10677233),INT64_C(5339919),INT64_C(2670123),INT64_C(1335082),INT64_C(667543),
    INT64_C(333772),INT64_C(166886),INT64_C(83443),INT64_C(41722),INT64_C(20861),INT64_C(10430),
    INT64_C(5215),INT64_C(2608),INT64_C(1304),INT64_C(652),INT64_C(326),INT64_C(163),INT64_C(81),
    INT64_C(41),INT64_C(20),INT64_C(10),INT64_C(5),INT64_C(3),INT64_C(1),INT64_C(1),INT64_C(0)
};

static int64_t shift_zero(int64_t value, unsigned shift)
{
    const uint64_t magnitude = value < 0 ? (uint64_t)(-value) : (uint64_t)value;
    const int64_t shifted = (int64_t)(magnitude >> shift);
    return value < 0 ? -shifted : shifted;
}

static int32_t atan2_turns_q31(int64_t y, int64_t x)
{
    int64_t z = 0, maximum, sx, sy;
    unsigned i;
    if (x < 0) { z = INT64_C(1073741824); x = -x; y = -y; }
    maximum = x > y ? x : y;
    if (y < 0 && -y > maximum) maximum = -y;
    while (maximum < (INT64_C(1) << 48)) { x *= 2; y *= 2; maximum *= 2; }
    for (i = 0u; i < 31u; ++i) {
        if (y > 0) {
            sx = shift_zero(x, i); sy = shift_zero(y, i);
            x += sy; y -= sx; z += atan_turns_q31[i];
        } else if (y < 0) {
            sx = shift_zero(x, i); sy = shift_zero(y, i);
            x -= sy; y += sx; z -= atan_turns_q31[i];
        }
    }
    return (int32_t)z;
}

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

bool geomaris_vector_angle3_q(const int16_t a_q15[3], const int16_t b_q15[3],
                        uint32_t *angle_turns_q0_32)
{
    int64_t cross[3], dot = 0, scaled_cross[3], scale, y, x;
    uint64_t maximum = 0u, square_sum, magnitude;
    unsigned shift = 0u;
    size_t i;
    int32_t phase_q31;
    if (a_q15 == NULL || b_q15 == NULL || angle_turns_q0_32 == NULL) return false;
    if ((a_q15[0] == 0 && a_q15[1] == 0 && a_q15[2] == 0) ||
        (b_q15[0] == 0 && b_q15[1] == 0 && b_q15[2] == 0)) return false;
    dot = (int64_t)a_q15[0] * b_q15[0] +
          (int64_t)a_q15[1] * b_q15[1] +
          (int64_t)a_q15[2] * b_q15[2];
    cross[0] = (int64_t)a_q15[1] * b_q15[2] - (int64_t)a_q15[2] * b_q15[1];
    cross[1] = (int64_t)a_q15[2] * b_q15[0] - (int64_t)a_q15[0] * b_q15[2];
    cross[2] = (int64_t)a_q15[0] * b_q15[1] - (int64_t)a_q15[1] * b_q15[0];
    for (i = 0u; i < 3u; ++i) {
        const uint64_t abs_component = cross[i] < 0 ? (uint64_t)(-cross[i]) : (uint64_t)cross[i];
        if (abs_component > maximum) maximum = abs_component;
    }
    if (maximum == 0u) {
        *angle_turns_q0_32 = dot < 0 ? UINT32_C(0x80000000) : 0u;
        return true;
    }
    while (maximum <= (UINT64_C(1) << 30)) { maximum *= 2u; ++shift; }
    scale = INT64_C(1) << shift;
    square_sum = 0u;
    for (i = 0u; i < 3u; ++i) {
        scaled_cross[i] = cross[i] * scale;
        square_sum += (uint64_t)(scaled_cross[i] * scaled_cross[i]);
    }
    magnitude = isqrt_u64(square_sum);
    x = dot * scale;
    y = (int64_t)magnitude;
    if (x >= 0 && x >= y * INT64_C(12500000)) {
        *angle_turns_q0_32 = 0u;
        return true;
    }
    if (x < 0 && -x >= y * INT64_C(12500000)) {
        *angle_turns_q0_32 = UINT32_C(0x80000000);
        return true;
    }
    phase_q31 = atan2_turns_q31(y, x);
    *angle_turns_q0_32 = (uint32_t)phase_q31 << 1;
    return true;
}
