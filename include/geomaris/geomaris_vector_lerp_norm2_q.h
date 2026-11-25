#ifndef GEOMARIS_GEOMARIS_VECTOR_LERP_NORM2_Q_H
#define GEOMARIS_GEOMARIS_VECTOR_LERP_NORM2_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Interpolate int16 Q15 components using Q0.16 t in [0,65536], nearest-even;
   normalize the rounded intermediate to symmetric Q15 unit length. */
bool geomaris_vector_lerp_norm2_q(const int16_t a[2], const int16_t b[2], uint32_t t_q16, int16_t out[2]);
#ifdef __cplusplus
}
#endif
#endif
