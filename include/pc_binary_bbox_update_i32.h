#ifndef RM_BINARY_BBOX_UPDATE_I32_H
#define RM_BINARY_BBOX_UPDATE_I32_H
#include "roundmath/pc_bbox_of_points2_i32.h"
#include <stdbool.h>
#include <stdint.h>
typedef struct { bool initialized; pc_bbox2_i32 bounds; } pc_bbox_accumulator2_i32;
/* Zero-initialize state, then include each streamed point. Invalid state/null
 * preserves it. */
bool pc_binary_bbox_update_i32(pc_bbox_accumulator2_i32 *state,
                               int32_t x, int32_t y);
#endif
