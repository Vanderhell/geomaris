#ifndef GEOMARIS_GEOMARIS_NEAREST_DIAGONAL2_I32_H
#define GEOMARIS_GEOMARIS_NEAREST_DIAGONAL2_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Select nearest of NE,NW,SW,SE (codes 0..3 CCW). Cardinal-axis ties choose
 * the next diagonal counterclockwise. Zero vector fails, preserving *out. */
bool geomaris_nearest_diagonal2_i32(int32_t dx, int32_t dy, uint8_t *out);
#ifdef __cplusplus
}
#endif
#endif
