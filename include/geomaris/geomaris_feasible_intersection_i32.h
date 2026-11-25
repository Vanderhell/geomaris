/* Public declaration; see the API reference for current contract and validation status. */
#ifndef GEOMARIS_GEOMARIS_FEASIBLE_INTERSECTION_I32_H
#define GEOMARIS_GEOMARIS_FEASIBLE_INTERSECTION_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
bool geomaris_feasible_intersection_i32(int32_t a_lower, int32_t a_upper,
                                  int32_t b_lower, int32_t b_upper,
                                  int32_t *out_lower, int32_t *out_upper);
#ifdef __cplusplus
}
#endif
#endif
