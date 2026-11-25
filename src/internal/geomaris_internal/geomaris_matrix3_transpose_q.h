#ifndef GEOMARIS_INTERNAL_GEOMARIS_MATRIX3_TRANSPOSE_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_MATRIX3_TRANSPOSE_Q_H
#include <stdbool.h>
#include "geomaris_matrix3_det_q.h"

bool geomaris_matrix3_transpose_q(const geomaris_matrix3_q15 *input, geomaris_matrix3_q15 *result);
#endif
