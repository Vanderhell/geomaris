#ifndef GEOMARIS_INTERNAL_CHECKED_SUB_I64_H
#define GEOMARIS_INTERNAL_CHECKED_SUB_I64_H
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
/* Private checked subtraction used by affine transforms. The checks avoid
 * evaluating a-b until its result is representable. */
static inline bool geomaris_checked_sub_i64(int64_t a, int64_t b, int64_t *result)
{
    int64_t value;
    if (result == 0) return false;
    if ((b > 0 && a < INT64_MIN + b) ||
        (b < 0 && a > INT64_MAX + b)) return false;
    value = a - b;
    *result = value;
    return true;
}
#endif
