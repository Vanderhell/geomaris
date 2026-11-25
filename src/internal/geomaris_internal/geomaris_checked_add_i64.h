#ifndef GEOMARIS_INTERNAL_GEOMARIS_CHECKED_ADD_I64_H
#define GEOMARIS_INTERNAL_GEOMARIS_CHECKED_ADD_I64_H
#include <stdbool.h>
#include <stdint.h>
/* Store a+b exactly. False for null output or signed overflow; failure writes
 * nothing to result. */
bool geomaris_checked_add_i64(int64_t a, int64_t b, int64_t *result);
#endif
