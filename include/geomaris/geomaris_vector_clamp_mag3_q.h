#ifndef GEOMARIS_GEOMARIS_VECTOR_CLAMP_MAG3_Q_H
#define GEOMARIS_GEOMARIS_VECTOR_CLAMP_MAG3_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>

/* Clamp signed-Q15 int16 3D vector magnitude to nonnegative raw-Q15 radius. */
bool geomaris_vector_clamp_mag3_q(const int16_t input_q15[3], int16_t max_magnitude_q15, int16_t output_q15[3]);
#ifdef __cplusplus
}
#endif
#endif
