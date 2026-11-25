#ifndef GEOMARIS_GEOMARIS_QUAT_TO_EULER_Q_H
#define GEOMARIS_GEOMARIS_QUAT_TO_EULER_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Active intrinsic XYZ/extrinsic ZYX; signed Q0.32 full-turn roll,pitch,yaw. */
bool geomaris_quat_to_euler_q(const int32_t quaternion_q1_30[4],int32_t euler_turns_q0_32[3]);
#ifdef __cplusplus
}
#endif
#endif
