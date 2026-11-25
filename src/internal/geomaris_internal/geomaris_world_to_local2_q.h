#ifndef GEOMARIS_INTERNAL_GEOMARIS_WORLD_TO_LOCAL2_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_WORLD_TO_LOCAL2_Q_H
#include "geomaris_internal/matrix2_q.h"
#include <stdbool.h>
#include <stdint.h>
bool geomaris_world_to_local2_q(const geomaris_matrix2_q *local_to_world_matrix,
                          const int32_t translation[2], const int32_t world[2],
                          unsigned fractional_bits, int32_t local[2]);
#endif
