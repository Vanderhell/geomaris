#include "geomaris_internal/triangle_centroid_i32.h"
#include "geomaris_internal/mean3_i32.h"

#include <stddef.h>

bool geomaris_triangle_centroid_i32(int32_t ax, int32_t ay,
                              int32_t bx, int32_t by,
                              int32_t cx, int32_t cy,
                              int32_t *centroid_x, int32_t *centroid_y)
{
    int32_t x;
    int32_t y;
    if (centroid_x == NULL || centroid_y == NULL || centroid_x == centroid_y) {
        return false;
    }
    x = geomaris_mean3_i32(ax, bx, cx);
    y = geomaris_mean3_i32(ay, by, cy);
    *centroid_x = x;
    *centroid_y = y;
    return true;
}
