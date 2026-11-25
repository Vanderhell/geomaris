#ifndef GEOMARIS_GEOMARIS_APPROX_SEGMENT_COUNT_U32_H
#define GEOMARIS_GEOMARIS_APPROX_SEGMENT_COUNT_U32_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Return the fewest linear segments approximating uniformly spaced samples
 * whose exact sampled absolute residual is at most tolerance_q. Count is
 * 2..256. Output is unchanged on invalid input. */
bool geomaris_approx_segment_count_u32(const int32_t *samples, uint32_t count,
                                 uint32_t tolerance_q,
                                 uint16_t *segment_count);

#ifdef __cplusplus
}
#endif
#endif
