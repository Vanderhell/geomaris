#include <stddef.h>
#include "geomaris_internal/polygon_evenodd_contains_i32.h"

#include "geomaris_internal/line_side_i32.h"

bool geomaris_polygon_evenodd_contains_i32(const geomaris_point_i32 *vertices,
                                     size_t vertex_count,
                                     int32_t point_x, int32_t point_y,
                                     bool *contains)
{
    size_t i;
    bool inside = false;
    if (vertices == NULL || contains == NULL || vertex_count < 3u) {
        return false;
    }
    for (i = 0u; i < vertex_count; ++i) {
        size_t next = (i + 1u == vertex_count) ? 0u : i + 1u;
        int32_t ax = vertices[i].x;
        int32_t ay = vertices[i].y;
        int32_t bx = vertices[next].x;
        int32_t by = vertices[next].y;
        int8_t side;
        if (ax == point_x && ay == point_y) {
            return false;
        }
        if (ax == bx && ay == by) {
            continue;
        }
        if (!geomaris_line_side_i32(ax, ay, bx, by, point_x, point_y, &side)) {
            return false;
        }
        if (side == 0 &&
            point_x >= (ax < bx ? ax : bx) && point_x <= (ax > bx ? ax : bx) &&
            point_y >= (ay < by ? ay : by) && point_y <= (ay > by ? ay : by)) {
            return false;
        }
        if (ay <= point_y) {
            if (by > point_y && side > 0) inside = !inside;
        } else if (by <= point_y && side < 0) {
            inside = !inside;
        }
    }
    *contains = inside;
    return true;
}
