#ifndef GEOMARIS_INTERNAL_GEOMARIS_ORIENT2_EXACT_I32_H
#define GEOMARIS_INTERNAL_GEOMARIS_ORIENT2_EXACT_I32_H
#include <stdint.h>

/* Exact sign of (B-A) x (C-A) over the full int32 coordinate domain.
 * Returns +1 for counter-clockwise, -1 for clockwise, and 0 for collinear,
 * including duplicate points. */
int8_t geomaris_orient2_exact_i32(int32_t ax, int32_t ay,
                            int32_t bx, int32_t by,
                            int32_t cx, int32_t cy);
#endif
