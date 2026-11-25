/* Public declaration; see the API reference for current contract and validation status. */
#ifndef GEOMARIS_INTERNAL_POLYGON_WINDING_NUMBER_I32_H
#define GEOMARIS_INTERNAL_POLYGON_WINDING_NUMBER_I32_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "geomaris_internal/point_i32.h"
bool geomaris_polygon_winding_number_i32(const geomaris_point_i32 *vertices,
                                   size_t vertex_count,
                                   int32_t point_x, int32_t point_y,
                                   int32_t *winding);
#endif
