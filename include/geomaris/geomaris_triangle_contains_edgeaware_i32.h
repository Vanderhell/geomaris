#ifndef GEOMARIS_GEOMARIS_TRIANGLE_CONTAINS_EDGEAWARE_I32_H
#define GEOMARIS_GEOMARIS_TRIANGLE_CONTAINS_EDGEAWARE_I32_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Closed edge-aware point-in-triangle test; false on degenerate triangles
 * or a null result pointer. The result is written only on success. */
bool geomaris_triangle_contains_edgeaware_i32(int32_t ax, int32_t ay,
    int32_t bx, int32_t by, int32_t cx, int32_t cy,
    int32_t px, int32_t py, bool *contains);
#ifdef __cplusplus
}
#endif
#endif
