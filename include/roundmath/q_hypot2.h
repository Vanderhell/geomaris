#ifndef RM_Q_HYPOT2_Q16_H
#define RM_Q_HYPOT2_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 hypot; nearest-even, false on output overflow, atomic on failure. */
bool pc_q_hypot2(int32_t x, int32_t y, int32_t *out);
#endif
