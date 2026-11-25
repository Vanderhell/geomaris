#ifndef GEOMARIS_INTERNAL_GEOMARIS_CAPSULE_OVERLAP2_I32_H
#define GEOMARIS_INTERNAL_GEOMARIS_CAPSULE_OVERLAP2_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Closed capsules defined by two segment endpoints and a uint32 radius. */
bool geomaris_capsule_overlap2_i32(int32_t ax0,int32_t ay0,int32_t ax1,int32_t ay1,uint32_t ar,
                             int32_t bx0,int32_t by0,int32_t bx1,int32_t by1,uint32_t br);
#endif
