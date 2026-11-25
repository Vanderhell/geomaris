#ifndef GEOMARIS_INTERNAL_GEOMARIS_MATRIX3_MUL_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_MATRIX3_MUL_Q_H
#include <stdbool.h>
#include "geomaris_matrix3_det_q.h"

/* Row-major signed Q15 matrix product; nearest-even rescaling to Q15. */
bool geomaris_matrix3_mul_q(const geomaris_matrix3_q15 *left, const geomaris_matrix3_q15 *right,
                      geomaris_matrix3_q15 *result);
#endif
