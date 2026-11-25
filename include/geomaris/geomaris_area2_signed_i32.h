#ifndef GEOMARIS_GEOMARIS_AREA2_SIGNED_I32_H
#define GEOMARIS_GEOMARIS_AREA2_SIGNED_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
typedef struct { int8_t sign; uint64_t magnitude; } geomaris_signed_area2_i32;
/* Exact signed doubled area determinant of three int32-coordinate points.
 * sign is -1/0/+1; magnitude is absolute twice-area. Null output fails and
 * preserves the output object. */
bool geomaris_area2_signed_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by,
                         int32_t cx,int32_t cy,geomaris_signed_area2_i32 *area);
#ifdef __cplusplus
}
#endif
#endif
