#ifndef GEOMARIS_INTERNAL_Q_HYPOT2_H
#define GEOMARIS_INTERNAL_Q_HYPOT2_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 hypot; nearest-even, false on output overflow, atomic on failure. */
bool geomaris_q_hypot2(int32_t x, int32_t y, int32_t *out);
#endif
