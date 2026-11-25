#ifndef GEOMARIS_GEOMARIS_AABB2_DISTANCE2_I32_H
#define GEOMARIS_GEOMARIS_AABB2_DISTANCE2_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Exact squared minimum Euclidean distance between two closed int32 AABBs.
 * Invalid bounds, null output, or uint64 overflow fail without writing. */
bool geomaris_aabb2_distance2_i32(int32_t a_min_x, int32_t a_min_y,
                            int32_t a_max_x, int32_t a_max_y,
                            int32_t b_min_x, int32_t b_min_y,
                            int32_t b_max_x, int32_t b_max_y,
                            uint64_t *out);
#ifdef __cplusplus
}
#endif
#endif
