#include <stddef.h>
#include "geomaris_internal/polygon_winding_number_i32.h"

#include "geomaris_internal/line_side_i32.h"

bool geomaris_polygon_winding_number_i32(const geomaris_point_i32 *vertices,
                                   size_t vertex_count,
                                   int32_t point_x, int32_t point_y,
                                   int32_t *winding)
{
    size_t i;
    int32_t result = 0;
    if (vertices == NULL || winding == NULL || vertex_count < 3u ||
        vertex_count > (size_t)INT32_MAX) {
        return false;
    }
    for (i = 0u; i < vertex_count; ++i) {
        size_t next = (i + 1u == vertex_count) ? 0u : i + 1u;
        int32_t ay = vertices[i].y;
        int32_t by = vertices[next].y;
        int8_t side;
        if (vertices[i].x == point_x && ay == point_y) {
            return false;
        }
        if (vertices[i].x == vertices[next].x && ay == by) {
            continue;
        }
        if (!geomaris_line_side_i32(vertices[i].x, ay, vertices[next].x, by,
                              point_x, point_y, &side)) {
            return false;
        }
        if (side == 0 &&
            point_x >= (vertices[i].x < vertices[next].x ? vertices[i].x : vertices[next].x) &&
            point_x <= (vertices[i].x > vertices[next].x ? vertices[i].x : vertices[next].x) &&
            point_y >= (ay < by ? ay : by) && point_y <= (ay > by ? ay : by)) {
            return false;
        }
        if (ay <= point_y) {
            if (by > point_y && side > 0) {
                ++result;
            }
        } else if (by <= point_y && side < 0) {
            --result;
        }
    }
    *winding = result;
    return true;
}
