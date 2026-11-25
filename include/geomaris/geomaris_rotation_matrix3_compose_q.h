#ifndef GEOMARIS_GEOMARIS_ROTATION_MATRIX3_COMPOSE_Q_H
#define GEOMARIS_GEOMARIS_ROTATION_MATRIX3_COMPOSE_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include "geomaris_matrix3_q.h"

#include <stdbool.h>

/* Compose active row-major Q1.30 transforms: output = left * right.
 * Failure preserves output; output may alias either input. */
bool geomaris_rotation_matrix3_compose_q(const geomaris_matrix3_q *left,
                                   const geomaris_matrix3_q *right,
                                   geomaris_matrix3_q *output);

#ifdef __cplusplus
}
#endif
#endif