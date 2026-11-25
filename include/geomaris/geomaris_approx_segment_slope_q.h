#ifndef GEOMARIS_GEOMARIS_APPROX_SEGMENT_SLOPE_Q_H
#define GEOMARIS_GEOMARIS_APPROX_SEGMENT_SLOPE_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Return (y1-y0)/(x1-x0) in signed Q(fractional_bits), nearest-even.
 * Reject zero dx, f>31 or an unrepresentable result; failure preserves output. */
bool geomaris_approx_segment_slope_q(int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                               unsigned fractional_bits, int32_t *slope_q);
#ifdef __cplusplus
}
#endif
#endif
