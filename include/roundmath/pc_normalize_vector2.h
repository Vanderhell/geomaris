#ifndef RM_Q_NORMALIZE_VECTOR2_EXPERIMENT_H
#define RM_Q_NORMALIZE_VECTOR2_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
/* Normalize direction to signed Q15 raw values scaled by 32768. */
bool pc_q_normalize_vector2_experiment(int32_t x,int32_t y,int32_t *x_q15,int32_t *y_q15);
#endif
