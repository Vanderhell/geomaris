#ifndef GEOMARIS_GEOMARIS_ROTATION_MATRIX3_FROM_EULER_Q_H
#define GEOMARIS_GEOMARIS_ROTATION_MATRIX3_FROM_EULER_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Active intrinsic XYZ/extrinsic ZYX, Q0.32 full-turn angles; row-major Q1.30. */
bool geomaris_rotation_matrix3_from_euler_q(uint32_t roll,uint32_t pitch,uint32_t yaw,int32_t output_q1_30[9]);
#ifdef __cplusplus
}
#endif
#endif