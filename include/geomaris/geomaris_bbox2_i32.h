#ifndef GEOMARIS_GEOMARIS_BBOX2_I32_H
#define GEOMARIS_GEOMARIS_BBOX2_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
typedef struct { int32_t x; int32_t y; } geomaris_point2_i32;
typedef struct { int32_t min_x; int32_t min_y; int32_t max_x; int32_t max_y; } geomaris_bbox2_i32;
#ifdef __cplusplus
}
#endif
#endif
