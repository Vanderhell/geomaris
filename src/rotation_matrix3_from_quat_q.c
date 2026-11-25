#include "geomaris_internal/geomaris_rotation_matrix3_from_quat_q.h"

#include "geomaris_internal/quat_normalize_q.h"

#include <stddef.h>
#include <stdint.h>

#define Q30_ONE INT32_C(1073741824)

static int64_t round_shift_q30(int64_t value)
{
    const uint64_t magnitude = value < 0 ? (uint64_t)(-value) : (uint64_t)value;
    uint64_t quotient = magnitude >> 30;
    const uint64_t remainder = magnitude & ((UINT64_C(1) << 30) - 1u);
    const uint64_t half = UINT64_C(1) << 29;

    if (remainder > half || (remainder == half && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    return value < 0 ? -(int64_t)quotient : (int64_t)quotient;
}

static int32_t clamp_q30(int64_t value)
{
    if (value > Q30_ONE) return Q30_ONE;
    if (value < -Q30_ONE) return -Q30_ONE;
    return (int32_t)value;
}

bool geomaris_rotation_matrix3_from_quat_q(const int32_t input_q1_30[4],
                                     geomaris_matrix3_q *output_q1_30)
{
    int32_t q[4];
    geomaris_matrix3_q result;
    int64_t w, x, y, z;

    if (input_q1_30 == NULL || output_q1_30 == NULL ||
        !geomaris_quat_normalize_q(input_q1_30, q)) {
        return false;
    }

    w = q[0];
    x = q[1];
    y = q[2];
    z = q[3];

    result.element[0] = clamp_q30(Q30_ONE - round_shift_q30(2 * (y*y + z*z)));
    result.element[1] = clamp_q30(round_shift_q30(2 * (x*y - w*z)));
    result.element[2] = clamp_q30(round_shift_q30(2 * (x*z + w*y)));
    result.element[3] = clamp_q30(round_shift_q30(2 * (x*y + w*z)));
    result.element[4] = clamp_q30(Q30_ONE - round_shift_q30(2 * (x*x + z*z)));
    result.element[5] = clamp_q30(round_shift_q30(2 * (y*z - w*x)));
    result.element[6] = clamp_q30(round_shift_q30(2 * (x*z - w*y)));
    result.element[7] = clamp_q30(round_shift_q30(2 * (y*z + w*x)));
    result.element[8] = clamp_q30(Q30_ONE - round_shift_q30(2 * (x*x + y*y)));

    *output_q1_30 = result;
    return true;
}
