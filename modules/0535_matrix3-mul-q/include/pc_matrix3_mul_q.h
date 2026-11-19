#ifndef RM_MATRIX3_MUL_Q_H
#define RM_MATRIX3_MUL_Q_H
#include <stdbool.h>
#include "pc_matrix3_det_q.h"

/* Row-major signed Q15 matrix product; nearest-even rescaling to Q15. */
bool pc_matrix3_mul_q(const pc_matrix3_q15 *left, const pc_matrix3_q15 *right,
                      pc_matrix3_q15 *result);
#endif
