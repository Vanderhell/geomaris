#ifndef GEOMARIS_GEOMARIS_AABB3_UNION_I32_H
#define GEOMARIS_GEOMARIS_AABB3_UNION_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Output order min_x,min_y,min_z,max_x,max_y,max_z. Invalid inputs or null
 * output return false without writes. */
bool geomaris_aabb3_union_i32(int32_t a0,int32_t a1,int32_t a2,int32_t a3,int32_t a4,int32_t a5,
                        int32_t b0,int32_t b1,int32_t b2,int32_t b3,int32_t b4,int32_t b5,
                        int32_t out[6]);
#ifdef __cplusplus
}
#endif
#endif
