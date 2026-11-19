#ifndef RM_MATRIX2_SCALE_Q_H
#define RM_MATRIX2_SCALE_Q_H
#include <stdbool.h>
#include <stdint.h>
#include "roundmath/matrix2_q.h"

/* Multiply each element by signed factor_q / 2^frac_bits, nearest-even. */
bool pc_matrix2_scale_q(const pc_matrix2_q *input, int32_t factor_q,
                        uint8_t frac_bits, pc_matrix2_q *result);
#endif
