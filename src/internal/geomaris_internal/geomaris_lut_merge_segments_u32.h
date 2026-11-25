#ifndef GEOMARIS_INTERNAL_GEOMARIS_LUT_MERGE_SEGMENTS_U32_H
#define GEOMARIS_INTERNAL_GEOMARIS_LUT_MERGE_SEGMENTS_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Exact collinear knot removal. Strictly increasing x in 0..65535.
 * Output index array must not overlap x, y or written. */
bool geomaris_lut_merge_segments_u32(const uint32_t *x, const uint32_t *y, uint32_t count,
                               uint32_t *indices, uint32_t capacity, uint32_t *written);
#endif
