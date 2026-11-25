#ifndef GEOMARIS_GEOMARIS_MATRIX2_SCALE_Q_H
#define GEOMARIS_GEOMARIS_MATRIX2_SCALE_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
#include "geomaris_matrix2_q.h"

/* Multiply each element by signed factor_q / 2^frac_bits, nearest-even. */
bool geomaris_matrix2_scale_q(const geomaris_matrix2_q *input, int32_t factor_q,
                        uint8_t frac_bits, geomaris_matrix2_q *result);
#ifdef __cplusplus
}
#endif
#endif
