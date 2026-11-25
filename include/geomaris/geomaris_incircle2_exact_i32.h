#ifndef GEOMARIS_GEOMARIS_INCIRCLE2_EXACT_I32_H
#define GEOMARIS_GEOMARIS_INCIRCLE2_EXACT_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>

/* Exact in-circle determinant sign for int32 points A,B,C and query D.
 * False for null output or collinear A,B,C; failure preserves *position.
 * For CCW ABC: +1 inside, 0 cocircular, -1 outside; sign reverses for CW. */
bool geomaris_incircle2_exact_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by,
                            int32_t cx,int32_t cy,int32_t dx,int32_t dy,
                            int8_t *position);
#ifdef __cplusplus
}
#endif
#endif
