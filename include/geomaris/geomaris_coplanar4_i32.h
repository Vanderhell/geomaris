#ifndef GEOMARIS_GEOMARIS_COPLANAR4_I32_H
#define GEOMARIS_GEOMARIS_COPLANAR4_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* True iff the four 3D integer points lie in one plane. Degenerate triples
 * (including duplicates) define a zero-volume set and return true. */
bool geomaris_coplanar4_i32(int32_t ax,int32_t ay,int32_t az,
                      int32_t bx,int32_t by,int32_t bz,
                      int32_t cx,int32_t cy,int32_t cz,
                      int32_t dx,int32_t dy,int32_t dz);
#ifdef __cplusplus
}
#endif
#endif
