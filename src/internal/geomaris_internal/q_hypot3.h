#ifndef GEOMARIS_INTERNAL_Q_HYPOT3_H
#define GEOMARIS_INTERNAL_Q_HYPOT3_H
#include <stdbool.h>
#include <stdint.h>
/* Nearest-even Euclidean norm of three same-scale signed Q raw values. */
bool geomaris_q_hypot3(int32_t x, int32_t y, int32_t z, int32_t *out);
#endif
