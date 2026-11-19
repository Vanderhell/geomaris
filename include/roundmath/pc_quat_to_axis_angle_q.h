#ifndef RM_QUAT_TO_AXIS_ANGLE_Q_H
#define RM_QUAT_TO_AXIS_ANGLE_Q_H

#include <stdbool.h>
#include <stdint.h>

typedef struct pc_quat_axis_angle_q {
    int32_t axis_q1_30[3];
    uint32_t angle_turns_q0_32;
} pc_quat_axis_angle_q;

/* Canonical angle [0, half-turn]; identity maps to zero axis and zero angle. */
bool pc_quat_to_axis_angle_q(const int32_t quaternion_q1_30[4],
                             pc_quat_axis_angle_q *result);

#endif
