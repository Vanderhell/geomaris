#ifndef PRIMITIVECORE_RM_ROTATION_MATRIX3_COMPOSE_Q_H
#define PRIMITIVECORE_RM_ROTATION_MATRIX3_COMPOSE_Q_H

#include "roundmath/matrix3_q.h"

#include <stdbool.h>

/* Compose active row-major Q1.30 transforms: output = left * right.
 * Failure preserves output; output may alias either input. */
bool pc_rotation_matrix3_compose_q(const pc_matrix3_q *left,
                                   const pc_matrix3_q *right,
                                   pc_matrix3_q *output);

#endif