#ifndef GEOMARIS_GEOMARIS_CAPSULE_CONTAINS2_I32_H
#define GEOMARIS_GEOMARIS_CAPSULE_CONTAINS2_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Closed capsule: segment A..B swept by a disk of radius r. */
bool geomaris_capsule_contains2_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by,
                              int32_t px,int32_t py,uint32_t r);
#ifdef __cplusplus
}
#endif
#endif
