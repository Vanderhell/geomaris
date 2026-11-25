#ifndef GEOMARIS_INTERNAL_GEOMARIS_AFFINE2_INVERSE_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_AFFINE2_INVERSE_Q_H
#include "geomaris_internal/matrix2_q.h"
#include <stdbool.h>
#include <stdint.h>
bool geomaris_affine2_inverse_q(const geomaris_matrix2_q *input, unsigned fractional_bits,
                          geomaris_matrix2_q *inverse);
#endif
