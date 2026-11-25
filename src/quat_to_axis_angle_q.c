#include "geomaris/geomaris_quat_to_axis_angle_q.h"
#include "geomaris_internal/quat_normalize_q.h"
#include "geomaris_internal/q_hypot3.h"

#include <stddef.h>

#define QUARTER_TURN UINT32_C(0x40000000)

static const int64_t atan_turns_q32[31] = {
    INT64_C(536870912), INT64_C(316933406), INT64_C(167458907), INT64_C(85004756),
    INT64_C(42667331), INT64_C(21354465), INT64_C(10679838), INT64_C(5340245),
    INT64_C(2670163), INT64_C(1335087), INT64_C(667544), INT64_C(333772),
    INT64_C(166886), INT64_C(83443), INT64_C(41722), INT64_C(20861),
    INT64_C(10430), INT64_C(5215), INT64_C(2608), INT64_C(1304), INT64_C(652),
    INT64_C(326), INT64_C(163), INT64_C(81), INT64_C(41), INT64_C(20),
    INT64_C(10), INT64_C(5), INT64_C(3), INT64_C(1), INT64_C(1)
};

static int64_t shift_zero(int64_t value, unsigned shift)
{
    uint64_t magnitude = value < 0 ? (uint64_t)(-value) : (uint64_t)value;
    int64_t quotient = (int64_t)(magnitude >> shift);
    return value < 0 ? -quotient : quotient;
}

static uint32_t atan2_phase_q0_32(int32_t x_q1_30, int32_t y_q1_30)
{
    int64_t x = x_q1_30;
    int64_t y = y_q1_30;
    int64_t z = 0;
    unsigned i;
    for (i = 0u; i < 31u; ++i) {
        int64_t sx = shift_zero(x, i);
        int64_t sy = shift_zero(y, i);
        if (y > 0) { x += sy; y -= sx; z += atan_turns_q32[i]; }
        else if (y < 0) { x -= sy; y += sx; z -= atan_turns_q32[i]; }
    }
    return (uint32_t)(uint64_t)z;
}

bool geomaris_quat_to_axis_angle_q(const int32_t quaternion[4], geomaris_quat_axis_angle_q *result)
{
    int32_t normalized[4];
    int32_t axis_quaternion[4];
    int32_t unit_axis[4];
    geomaris_quat_axis_angle_q value;
    int32_t vector_norm;
    bool negate;
    unsigned i;
    if (quaternion == NULL || result == NULL) return false;
    if (!geomaris_quat_normalize_q(quaternion, normalized)) return false;
    negate = normalized[0] < 0;
    if (normalized[0] == 0) {
        for (i = 1u; i < 4u; ++i) {
            if (normalized[i] != 0) {
                negate = normalized[i] < 0;
                break;
            }
        }
    }
    if (negate) {
        for (i = 0u; i < 4u; ++i) normalized[i] = -normalized[i];
    }
    if (!geomaris_q_hypot3(normalized[1], normalized[2], normalized[3], &vector_norm)) return false;
    if (vector_norm == 0) {
        value.axis_q1_30[0] = value.axis_q1_30[1] = value.axis_q1_30[2] = 0;
        value.angle_turns_q0_32 = 0u;
        *result = value;
        return true;
    }
    axis_quaternion[0] = 0;
    axis_quaternion[1] = normalized[1];
    axis_quaternion[2] = normalized[2];
    axis_quaternion[3] = normalized[3];
    if (!geomaris_quat_normalize_q(axis_quaternion, unit_axis)) return false;
    for (i = 0u; i < 3u; ++i) value.axis_q1_30[i] = unit_axis[i + 1u];
    {
        uint32_t half_angle = atan2_phase_q0_32(normalized[0], vector_norm);
        if (half_angle > QUARTER_TURN) half_angle = QUARTER_TURN;
        value.angle_turns_q0_32 = half_angle << 1;
    }
    *result = value;
    return true;
}
