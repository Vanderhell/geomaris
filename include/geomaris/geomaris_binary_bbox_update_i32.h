#ifndef GEOMARIS_GEOMARIS_BINARY_BBOX_UPDATE_I32_H
#define GEOMARIS_GEOMARIS_BINARY_BBOX_UPDATE_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include "geomaris_bbox2_i32.h"
#include <stdbool.h>
#include <stdint.h>
typedef struct { bool initialized; geomaris_bbox2_i32 bounds; } geomaris_bbox_accumulator2_i32;
/* Zero-initialize state, then include each streamed point. Invalid state/null
 * preserves it. */
bool geomaris_binary_bbox_update_i32(geomaris_bbox_accumulator2_i32 *state,
                               int32_t x, int32_t y);
#ifdef __cplusplus
}
#endif
#endif
