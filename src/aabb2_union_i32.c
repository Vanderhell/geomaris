#include "geomaris/geomaris_aabb2_union_i32.h"

bool geomaris_aabb2_union_i32(int32_t a_min_x, int32_t a_min_y,
                        int32_t a_max_x, int32_t a_max_y,
                        int32_t b_min_x, int32_t b_min_y,
                        int32_t b_max_x, int32_t b_max_y,
                        int32_t out[4])
{
    int32_t result[4];
    if (out == 0 || a_min_x > a_max_x || a_min_y > a_max_y ||
        b_min_x > b_max_x || b_min_y > b_max_y) return false;
    result[0] = a_min_x < b_min_x ? a_min_x : b_min_x;
    result[1] = a_min_y < b_min_y ? a_min_y : b_min_y;
    result[2] = a_max_x > b_max_x ? a_max_x : b_max_x;
    result[3] = a_max_y > b_max_y ? a_max_y : b_max_y;
    out[0] = result[0]; out[1] = result[1];
    out[2] = result[2]; out[3] = result[3];
    return true;
}
