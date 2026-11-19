#ifndef RM_WORLD_TO_LOCAL2_Q_H
#define RM_WORLD_TO_LOCAL2_Q_H
#include "roundmath/matrix2_q.h"
#include <stdbool.h>
#include <stdint.h>
bool pc_world_to_local2_q(const pc_matrix2_q *local_to_world_matrix,
                          const int32_t translation[2], const int32_t world[2],
                          unsigned fractional_bits, int32_t local[2]);
#endif
