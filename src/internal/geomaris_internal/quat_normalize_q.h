#ifndef GEOMARIS_INTERNAL_QUAT_NORMALIZE_Q_H
#define GEOMARIS_INTERNAL_QUAT_NORMALIZE_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Normalize scalar-first Q1.30 quaternion; reject zero and preserve output. */
bool geomaris_quat_normalize_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);

#endif
