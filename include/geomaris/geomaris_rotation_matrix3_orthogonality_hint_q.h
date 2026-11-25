#ifndef GEOMARIS_GEOMARIS_ROTATION_MATRIX3_ORTHOGONALITY_HINT_Q_H
#define GEOMARIS_GEOMARIS_ROTATION_MATRIX3_ORTHOGONALITY_HINT_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include "geomaris_matrix3_q.h"
#include <stdbool.h>
#include <stdint.h>
/* Return the maximum raw Q2.60 row-dot residual from the identity matrix. */
bool geomaris_rotation_matrix3_orthogonality_hint_q(const geomaris_matrix3_q *matrix_q1_30,
                                              uint64_t *max_residual_q2_60);
#ifdef __cplusplus
}
#endif
#endif