#ifndef GEOMARIS_GEOMARIS_LUT_REDUCE_POINTS_U32_H
#define GEOMARIS_GEOMARIS_LUT_REDUCE_POINTS_U32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Uniform x positions, keep endpoints and every change of adjacent slope.
 * Output indices must be disjoint from values and written count. */
bool geomaris_lut_reduce_points_u32(const uint32_t *values, uint32_t count,
                              uint32_t *indices, uint32_t capacity,
                              uint32_t *written);
#ifdef __cplusplus
}
#endif
#endif
