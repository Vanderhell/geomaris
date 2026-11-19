#ifndef RM_AFFINE2_INVERSE_Q_H
#define RM_AFFINE2_INVERSE_Q_H
#include "roundmath/matrix2_q.h"
#include <stdbool.h>
#include <stdint.h>
bool pc_affine2_inverse_q(const pc_matrix2_q *input, unsigned fractional_bits,
                          pc_matrix2_q *inverse);
#endif
