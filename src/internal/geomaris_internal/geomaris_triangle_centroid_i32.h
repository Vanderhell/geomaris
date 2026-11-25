/* Public declaration; see the API reference for current contract and validation status. */
#ifndef GEOMARIS_INTERNAL_GEOMARIS_TRIANGLE_CENTROID_I32_H
#define GEOMARIS_INTERNAL_GEOMARIS_TRIANGLE_CENTROID_I32_H
#include <stdbool.h>
#include <stdint.h>
bool geomaris_triangle_centroid_i32(int32_t ax, int32_t ay,
                              int32_t bx, int32_t by,
                              int32_t cx, int32_t cy,
                              int32_t *centroid_x, int32_t *centroid_y);
#endif
