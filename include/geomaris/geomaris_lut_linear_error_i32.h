#ifndef GEOMARIS_GEOMARIS_LUT_LINEAR_ERROR_I32_H
#define GEOMARIS_GEOMARIS_LUT_LINEAR_ERROR_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Max absolute sample deviation from endpoint line, numerator/(count-1).
 * count 2..65536, uniformly spaced sample positions; output on success only. */
bool geomaris_lut_linear_error_i32(const int32_t *samples, uint32_t count,
                             uint64_t *numerator);
#ifdef __cplusplus
}
#endif
#endif
