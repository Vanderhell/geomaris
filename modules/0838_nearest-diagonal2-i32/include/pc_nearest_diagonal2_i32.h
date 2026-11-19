#ifndef RM_NEAREST_DIAGONAL2_I32_H
#define RM_NEAREST_DIAGONAL2_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Select nearest of NE,NW,SW,SE (codes 0..3 CCW). Cardinal-axis ties choose
 * the next diagonal counterclockwise. Zero vector fails, preserving *out. */
bool pc_nearest_diagonal2_i32(int32_t dx, int32_t dy, uint8_t *out);
#endif
