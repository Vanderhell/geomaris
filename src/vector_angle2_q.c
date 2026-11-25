#include "geomaris/geomaris_vector_angle2_q.h"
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

bool geomaris_vector_angle2_q(const int16_t a_q15[2], const int16_t b_q15[2],
                        uint32_t *angle_turns_q0_32)
{
    int64_t dot, cross;
    int32_t phase_q31;
    if (a_q15 == NULL || b_q15 == NULL || angle_turns_q0_32 == NULL) return false;
    if ((a_q15[0] == 0 && a_q15[1] == 0) || (b_q15[0] == 0 && b_q15[1] == 0)) return false;
    dot = (int64_t)a_q15[0] * b_q15[0] + (int64_t)a_q15[1] * b_q15[1];
    cross = (int64_t)a_q15[0] * b_q15[1] - (int64_t)a_q15[1] * b_q15[0];
    if (cross < 0) cross = -cross;
    phase_q31 = atan2_turns_q31(cross, dot);
    *angle_turns_q0_32 = (uint32_t)phase_q31 << 1;
    return true;
}
