#include "geomaris_internal/triangle_contains_edgeaware_i32.h"

#include <stddef.h>

#include "geomaris_internal/line_side_i32.h"

bool geomaris_triangle_contains_edgeaware_i32(int32_t ax, int32_t ay,
                                        int32_t bx, int32_t by,
                                        int32_t cx, int32_t cy,
                                        int32_t px, int32_t py,
                                        bool *contains)
{
    int8_t winding;
    int8_t side_ab;
    int8_t side_bc;
    int8_t side_ca;
    bool result;

    if (contains == NULL || (ax == bx && ay == by) ||
        (bx == cx && by == cy) || (cx == ax && cy == ay)) {
        return false;
    }
    if (!geomaris_line_side_i32(ax, ay, bx, by, cx, cy, &winding) || winding == 0) {
        return false;
    }
    if (!geomaris_line_side_i32(ax, ay, bx, by, px, py, &side_ab) ||
        !geomaris_line_side_i32(bx, by, cx, cy, px, py, &side_bc) ||
        !geomaris_line_side_i32(cx, cy, ax, ay, px, py, &side_ca)) {
        return false;
    }
    if (winding > 0) {
        result = side_ab >= 0 && side_bc >= 0 && side_ca >= 0;
    } else {
        result = side_ab <= 0 && side_bc <= 0 && side_ca <= 0;
    }
    *contains = result;
    return true;
}
