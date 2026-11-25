#ifndef GEOMARIS_GEOMARIS_LENS_RADIAL_R2_Q_H
#define GEOMARIS_GEOMARIS_LENS_RADIAL_R2_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Exact x^2+y^2 for normalized Q1.30 coordinates in [-1,+1]. The result is
 * raw unsigned Q2.60. False for null output or out-of-domain inputs; failure
 * preserves *r2_q2_60. */
bool geomaris_lens_radial_r2_q(int32_t x_q1_30, int32_t y_q1_30,
                         uint64_t *r2_q2_60);

#ifdef __cplusplus
}
#endif
#endif
