#ifndef GEOMARIS_GEOMARIS_APPROX_SPLIT_POINT_U32_H
#define GEOMARIS_GEOMARIS_APPROX_SPLIT_POINT_U32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Choose the lowest interior index minimizing maximum exact sampled absolute
 * error for two endpoint-linear segments. Count is 3..256, uniformly spaced. */
bool geomaris_approx_split_point_u32(const int32_t *samples, uint32_t count,
                               uint32_t *split_index);
#ifdef __cplusplus
}
#endif
#endif
