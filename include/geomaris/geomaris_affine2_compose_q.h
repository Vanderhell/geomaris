#ifndef GEOMARIS_GEOMARIS_AFFINE2_COMPOSE_Q_H
#define GEOMARIS_GEOMARIS_AFFINE2_COMPOSE_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include "geomaris_matrix2_q.h"
#include <stdbool.h>
#include <stdint.h>
bool geomaris_affine2_compose_q(const geomaris_matrix2_q *outer_matrix, const int32_t outer_translation[2],
                          const geomaris_matrix2_q *inner_matrix, const int32_t inner_translation[2],
                          unsigned fractional_bits, geomaris_matrix2_q *output_matrix,
                          int32_t output_translation[2]);
#ifdef __cplusplus
}
#endif
#endif
