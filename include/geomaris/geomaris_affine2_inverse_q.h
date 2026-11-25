#ifndef GEOMARIS_GEOMARIS_AFFINE2_INVERSE_Q_H
#define GEOMARIS_GEOMARIS_AFFINE2_INVERSE_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include "geomaris_matrix2_q.h"
#include <stdbool.h>
#include <stdint.h>
bool geomaris_affine2_inverse_q(const geomaris_matrix2_q *input, unsigned fractional_bits,
                          geomaris_matrix2_q *inverse);
#ifdef __cplusplus
}
#endif
#endif
