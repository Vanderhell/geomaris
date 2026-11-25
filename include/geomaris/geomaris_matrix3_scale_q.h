#ifndef GEOMARIS_GEOMARIS_MATRIX3_SCALE_Q_H
#define GEOMARIS_GEOMARIS_MATRIX3_SCALE_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
#include "geomaris/geomaris_matrix3_det_q.h"

/* Scale each signed Q15 raw element by factor_q / 2^frac_bits, nearest-even. */
bool geomaris_matrix3_scale_q(const geomaris_matrix3_q15 *input, int32_t factor_q,
                        uint8_t frac_bits, geomaris_matrix3_q15 *result);
#ifdef __cplusplus
}
#endif
#endif
