#ifndef GEOMARIS_GEOMARIS_CROSS_TRACK_ERROR_Q_H
#define GEOMARIS_GEOMARIS_CROSS_TRACK_ERROR_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Signed perpendicular distance of point P from directed infinite line A->B.
 * Coordinates are raw signed Q15 int16 values; output is signed raw Q15 in
 * int32, rounded to nearest-even. False on degenerate A==B or null output;
 * failure preserves *out. Positive means P is left of A->B. */
bool geomaris_cross_track_error_q(int16_t ax, int16_t ay, int16_t bx, int16_t by,
                            int16_t px, int16_t py, int32_t *out);
#ifdef __cplusplus
}
#endif
#endif
