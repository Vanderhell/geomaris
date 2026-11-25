#ifndef GEOMARIS_GEOMARIS_AABB3_DISTANCE2_I32_H
#define GEOMARIS_GEOMARIS_AABB3_DISTANCE2_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
bool geomaris_aabb3_distance2_i32(int32_t ax0,int32_t ay0,int32_t az0,int32_t ax1,int32_t ay1,int32_t az1,
                            int32_t bx0,int32_t by0,int32_t bz0,int32_t bx1,int32_t by1,int32_t bz1,
                            uint64_t *out);
#ifdef __cplusplus
}
#endif
#endif
