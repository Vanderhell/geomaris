#include "geomaris/geomaris_aabb2_distance2_i32.h"
#include <stddef.h>

static uint64_t axis_gap(int32_t a_min, int32_t a_max,
                         int32_t b_min, int32_t b_max)
{
    if (a_max < b_min) return (uint64_t)((int64_t)b_min - (int64_t)a_max);
    if (b_max < a_min) return (uint64_t)((int64_t)a_min - (int64_t)b_max);
    return 0u;
}

bool geomaris_aabb2_distance2_i32(int32_t a_min_x, int32_t a_min_y,
                            int32_t a_max_x, int32_t a_max_y,
                            int32_t b_min_x, int32_t b_min_y,
                            int32_t b_max_x, int32_t b_max_y,
                            uint64_t *out)
{
    uint64_t dx, dy, dx2, dy2;
    if (out == NULL || a_min_x > a_max_x || a_min_y > a_max_y ||
        b_min_x > b_max_x || b_min_y > b_max_y) return false;
    dx = axis_gap(a_min_x, a_max_x, b_min_x, b_max_x);
    dy = axis_gap(a_min_y, a_max_y, b_min_y, b_max_y);
    dx2 = dx * dx;
    dy2 = dy * dy;
    if (UINT64_MAX - dx2 < dy2) return false;
    *out = dx2 + dy2;
    return true;
}
