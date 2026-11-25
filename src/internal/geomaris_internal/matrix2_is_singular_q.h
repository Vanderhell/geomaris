/* Public declaration; see the API reference for current contract and validation status. */
#ifndef GEOMARIS_INTERNAL_MATRIX2_IS_SINGULAR_Q_H
#define GEOMARIS_INTERNAL_MATRIX2_IS_SINGULAR_Q_H
#include <stdbool.h>
#include "geomaris_internal/matrix2_q.h"
bool geomaris_matrix2_is_singular_q(const geomaris_matrix2_q *matrix, bool *is_singular);
#endif
