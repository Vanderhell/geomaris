#ifndef GEOMARIS_GEOMARIS_AABB2_UNION_I32_H
#define GEOMARIS_GEOMARIS_AABB2_UNION_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>

/* Union of two valid closed AABBs. Invalid bounds or null output => false,
 * with output unchanged. Output order is min_x,min_y,max_x,max_y. */
bool geomaris_aabb2_union_i32(int32_t a_min_x, int32_t a_min_y,
                        int32_t a_max_x, int32_t a_max_y,
                        int32_t b_min_x, int32_t b_min_y,
                        int32_t b_max_x, int32_t b_max_y,
                        int32_t out[4]);
#ifdef __cplusplus
}
#endif
#endif
