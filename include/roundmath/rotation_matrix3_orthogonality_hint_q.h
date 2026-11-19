#ifndef RM_ROTATION_MATRIX3_ORTHOGONALITY_HINT_Q_H
#define RM_ROTATION_MATRIX3_ORTHOGONALITY_HINT_Q_H
#include "roundmath/matrix3_q.h"
#include <stdbool.h>
#include <stdint.h>
/* Return the maximum raw Q2.60 row-dot residual from the identity matrix. */
bool pc_rotation_matrix3_orthogonality_hint_q(const pc_matrix3_q *matrix_q1_30,
                                              uint64_t *max_residual_q2_60);
#endif