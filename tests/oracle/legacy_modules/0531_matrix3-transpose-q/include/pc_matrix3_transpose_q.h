#ifndef RM_MATRIX3_TRANSPOSE_Q_H
#define RM_MATRIX3_TRANSPOSE_Q_H
#include <stdbool.h>
#include "pc_matrix3_det_q.h"

bool pc_matrix3_transpose_q(const pc_matrix3_q15 *input, pc_matrix3_q15 *result);
#endif
