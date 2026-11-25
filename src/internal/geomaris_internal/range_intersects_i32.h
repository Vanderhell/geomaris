#ifndef GEOMARIS_INTERNAL_RANGE_INTERSECTS_I32_H
#define GEOMARIS_INTERNAL_RANGE_INTERSECTS_I32_H
#include <stdbool.h>
#include <stdint.h>
bool geomaris_range_intersects_i32(int32_t a_lower, int32_t a_upper,
                             int32_t b_lower, int32_t b_upper);
#endif
