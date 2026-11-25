#ifndef GEOMARIS_GEOMARIS_QUAT_INVERSE_Q_H
#define GEOMARIS_GEOMARIS_QUAT_INVERSE_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Compute the general scalar-first Q1.30 inverse; reject zero/unrepresentable. */
bool geomaris_quat_inverse_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);

#ifdef __cplusplus
}
#endif
#endif
