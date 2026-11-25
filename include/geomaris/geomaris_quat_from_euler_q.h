#ifndef GEOMARIS_GEOMARIS_QUAT_FROM_EULER_Q_H
#define GEOMARIS_GEOMARIS_QUAT_FROM_EULER_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Active intrinsic XYZ / extrinsic ZYX roll-pitch-yaw; angles are Q0.32 turns. */
bool geomaris_quat_from_euler_q(uint32_t roll_turns_q0_32,uint32_t pitch_turns_q0_32,
                          uint32_t yaw_turns_q0_32,int32_t output_q1_30[4]);
#ifdef __cplusplus
}
#endif
#endif
