#ifndef RM_MATRIX3_SCALE_Q_H
#define RM_MATRIX3_SCALE_Q_H
#include <stdbool.h>
#include <stdint.h>
#include "pc_matrix3_det_q.h"

/* Scale each signed Q15 raw element by factor_q / 2^frac_bits, nearest-even. */
bool pc_matrix3_scale_q(const pc_matrix3_q15 *input, int32_t factor_q,
                        uint8_t frac_bits, pc_matrix3_q15 *result);
#endif
