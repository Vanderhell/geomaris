#ifndef GEOMARIS_GEOMARIS_ALONG_TRACK_PROGRESS_Q_H
#define GEOMARIS_GEOMARIS_ALONG_TRACK_PROGRESS_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Signed projection of P-A onto directed line A->B. Inputs are raw Q15
 * int16; result is signed raw Q15 int32, nearest-even. False on A==B or
 * null output; failure preserves *out. Positive means forward along A->B. */
bool geomaris_along_track_progress_q(int16_t ax, int16_t ay, int16_t bx, int16_t by,
                               int16_t px, int16_t py, int32_t *out);
#ifdef __cplusplus
}
#endif
#endif
