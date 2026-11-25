#ifndef GEOMARIS_GEOMARIS_SPHERE_CONTAINS3_I32_H
#define GEOMARIS_GEOMARIS_SPHERE_CONTAINS3_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
bool geomaris_sphere_contains3_i32(int32_t cx,int32_t cy,int32_t cz,uint32_t radius,
                             int32_t x,int32_t y,int32_t z);
#ifdef __cplusplus
}
#endif
#endif
