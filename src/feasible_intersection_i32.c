#include "geomaris_internal/feasible_intersection_i32.h"
#include <stddef.h>

bool geomaris_feasible_intersection_i32(int32_t a_lower, int32_t a_upper,
                                  int32_t b_lower, int32_t b_upper,
                                  int32_t *out_lower, int32_t *out_upper)
{
    const int32_t lower = a_lower > b_lower ? a_lower : b_lower;
    const int32_t upper = a_upper < b_upper ? a_upper : b_upper;
    if (out_lower == NULL || out_upper == NULL || out_lower == out_upper ||
        a_lower > a_upper || b_lower > b_upper || lower > upper) return false;
    *out_lower = lower;
    *out_upper = upper;
    return true;
}
