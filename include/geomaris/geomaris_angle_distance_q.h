#ifndef GEOMARIS_GEOMARIS_ANGLE_DISTANCE_Q_H
#define GEOMARIS_GEOMARIS_ANGLE_DISTANCE_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Return shortest unsigned distance on the discrete Q16.16 radian
 * circle (period 411775 raw codes). Inputs may be any int32_t raw codes. */
bool geomaris_angle_distance_q(int32_t a_q16, int32_t b_q16, uint32_t *distance_q16);

#ifdef __cplusplus
}
#endif
#endif
