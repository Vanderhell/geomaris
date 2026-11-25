#ifndef GEOMARIS_INTERNAL_GEOMARIS_QUAT_CONJUGATE_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_QUAT_CONJUGATE_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Conjugate scalar-first Q1.30 quaternion; reject unnegatable INT32_MIN. */
bool geomaris_quat_conjugate_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);

#endif
