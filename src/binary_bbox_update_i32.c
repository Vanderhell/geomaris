#include "geomaris/geomaris_binary_bbox_update_i32.h"
#include <stddef.h>

bool geomaris_binary_bbox_update_i32(geomaris_bbox_accumulator2_i32 *state,
                               int32_t x, int32_t y)
{
    geomaris_bbox_accumulator2_i32 next;
    if (state == NULL) return false;
    next = *state;
    if (!next.initialized) {
        next.bounds.min_x = x;
        next.bounds.max_x = x;
        next.bounds.min_y = y;
        next.bounds.max_y = y;
        next.initialized = true;
    } else {
        if (next.bounds.min_x > next.bounds.max_x ||
            next.bounds.min_y > next.bounds.max_y) return false;
        if (x < next.bounds.min_x) next.bounds.min_x = x;
        if (x > next.bounds.max_x) next.bounds.max_x = x;
        if (y < next.bounds.min_y) next.bounds.min_y = y;
        if (y > next.bounds.max_y) next.bounds.max_y = y;
    }
    *state = next;
    return true;
}
