#ifndef GEOMARIS_INTERNAL_GEOMARIS_ROTATION_MATRIX3_APPLY_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_ROTATION_MATRIX3_APPLY_Q_H
#include "geomaris_internal/matrix3_q.h"
#include <stdbool.h>
#include <stdint.h>
/* Apply a row-major Q1.30 matrix to a Q1.30 vector. Each dot product is
 * rounded nearest-even once. False on invalid pointers, int64 sum overflow,
 * or int32 output overflow; failure preserves output. Output may alias vector. */
bool geomaris_rotation_matrix3_apply_q(const geomaris_matrix3_q *matrix_q1_30,
                                 const int32_t vector_q1_30[3],
                                 int32_t output_q1_30[3]);
#endif