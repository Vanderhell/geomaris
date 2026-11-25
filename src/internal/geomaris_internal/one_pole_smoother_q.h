#ifndef GEOMARIS_INTERNAL_ONE_POLE_SMOOTHER_Q_H
#define GEOMARIS_INTERNAL_ONE_POLE_SMOOTHER_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Update caller-owned state toward input by Q16 alpha: state +=
 * round_nearest_even((input-state)*alpha_q16/65536). Alpha is [0,65536].
 * Invalid pointer/coefficient returns false without changing state. */
bool geomaris_one_pole_smoother_q(int32_t input, uint32_t alpha_q16, int32_t *state);
#endif
