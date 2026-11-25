#ifndef GEOMARIS_INTERNAL_GEOMARIS_LINE_SIDE_I32_H
#define GEOMARIS_INTERNAL_GEOMARIS_LINE_SIDE_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Exact side of directed line A->B: +1 left, -1 right, 0 collinear.
 * Degenerate A==B returns false and preserves side.
 */
bool geomaris_experiment_line_side_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by,
                                 int32_t px,int32_t py,int8_t *side);
#endif
