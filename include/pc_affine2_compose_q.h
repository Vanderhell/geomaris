#ifndef RM_AFFINE2_COMPOSE_Q_H
#define RM_AFFINE2_COMPOSE_Q_H
#include "roundmath/matrix2_q.h"
#include <stdbool.h>
#include <stdint.h>
bool pc_affine2_compose_q(const pc_matrix2_q *outer_matrix, const int32_t outer_translation[2],
                          const pc_matrix2_q *inner_matrix, const int32_t inner_translation[2],
                          unsigned fractional_bits, pc_matrix2_q *output_matrix,
                          int32_t output_translation[2]);
#endif
