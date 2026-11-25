#ifndef GEOMARIS_INTERNAL_GEOMARIS_BBOX_OF_POINTS2_I32_H
#define GEOMARIS_INTERNAL_GEOMARIS_BBOX_OF_POINTS2_I32_H
#include <stdbool.h>
#include "geomaris/geomaris_bbox2_i32.h"
#include <stddef.h>
#include <stdint.h>
/* Compute the closed AABB of count points. Reject null pointers or count==0;
 * on failure, preserve *bounds. The input array is read-only. */
bool geomaris_bbox_of_points2_i32(const geomaris_point2_i32 *points,size_t count,geomaris_bbox2_i32 *bounds);
#endif
