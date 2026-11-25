#include "geomaris/geomaris_orient2_exact_i32.h"
#include "geomaris_internal/line_side_i32.h"

int8_t geomaris_orient2_exact_i32(int32_t ax, int32_t ay,
                            int32_t bx, int32_t by,
                            int32_t cx, int32_t cy)
{
    int8_t side = 0;
    if (ax == bx && ay == by) return 0;
    (void)geomaris_line_side_i32(ax, ay, bx, by, cx, cy, &side);
    return side;
}
