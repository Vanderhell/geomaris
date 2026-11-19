#ifndef RM_RANGE_INTERSECTS_I32_H
#define RM_RANGE_INTERSECTS_I32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_range_intersects_i32(int32_t a_lower, int32_t a_upper,
                             int32_t b_lower, int32_t b_upper);
#endif
