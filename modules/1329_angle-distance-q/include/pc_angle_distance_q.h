#ifndef RM_ANGLE_DISTANCE_Q_H
#define RM_ANGLE_DISTANCE_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Return shortest unsigned distance on RoundMath's discrete Q16.16 radian
 * circle (period 411775 raw codes). Inputs may be any int32_t raw codes. */
bool pc_angle_distance_q(int32_t a_q16, int32_t b_q16, uint32_t *distance_q16);

#endif
