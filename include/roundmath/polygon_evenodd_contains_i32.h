/* Provisional declaration generated from candidate source; review before release. */
#ifndef PC_COLLECTION2_POLYGON_EVENODD_CONTAINS_I32_H
#define PC_COLLECTION2_POLYGON_EVENODD_CONTAINS_I32_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "roundmath/point_i32.h"
bool pc_polygon_evenodd_contains_i32(const pc_point_i32 *vertices,
                                     size_t vertex_count,
                                     int32_t point_x, int32_t point_y,
                                     bool *contains);
#endif
