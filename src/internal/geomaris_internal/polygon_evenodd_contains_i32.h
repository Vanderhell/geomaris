/* Public declaration; see the API reference for current contract and validation status. */
#ifndef GEOMARIS_INTERNAL_POLYGON_EVENODD_CONTAINS_I32_H
#define GEOMARIS_INTERNAL_POLYGON_EVENODD_CONTAINS_I32_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "geomaris_internal/point_i32.h"
bool geomaris_polygon_evenodd_contains_i32(const geomaris_point_i32 *vertices,
                                     size_t vertex_count,
                                     int32_t point_x, int32_t point_y,
                                     bool *contains);
#endif
