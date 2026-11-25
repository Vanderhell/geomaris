#ifndef GEOMARIS_GEOMARIS_NORMALIZE_VECTOR2_H
#define GEOMARIS_GEOMARIS_NORMALIZE_VECTOR2_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Normalize direction to signed Q15 raw values scaled by 32768. */
bool geomaris_q_normalize_vector2_experiment(int32_t x,int32_t y,int32_t *x_q15,int32_t *y_q15);
#ifdef __cplusplus
}
#endif
#endif
