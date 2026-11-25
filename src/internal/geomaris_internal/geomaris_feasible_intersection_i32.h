/* Public declaration; see the API reference for current contract and validation status. */
#ifndef GEOMARIS_INTERNAL_GEOMARIS_FEASIBLE_INTERSECTION_I32_H
#define GEOMARIS_INTERNAL_GEOMARIS_FEASIBLE_INTERSECTION_I32_H
#include <stdbool.h>
#include <stdint.h>
bool geomaris_feasible_intersection_i32(int32_t a_lower, int32_t a_upper,
                                  int32_t b_lower, int32_t b_upper,
                                  int32_t *out_lower, int32_t *out_upper);
#endif
