#ifndef GEOMARIS_GEOMARIS_QUAT_ANGLE_ERROR_Q_H
#define GEOMARIS_GEOMARIS_QUAT_ANGLE_ERROR_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Shortest physical rotation angle between quaternions as Q0.32 full turns. */
bool geomaris_quat_angle_error_q(const int32_t a_q1_30[4], const int32_t b_q1_30[4],
                           uint32_t *angle_turns_q0_32);
#ifdef __cplusplus
}
#endif
#endif
