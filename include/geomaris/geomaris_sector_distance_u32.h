#ifndef GEOMARIS_GEOMARIS_SECTOR_DISTANCE_U32_H
#define GEOMARIS_GEOMARIS_SECTOR_DISTANCE_U32_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* Shortest unsigned distance on the uint32 phase ring; result is <= 2^31. */
uint32_t geomaris_sector_distance_u32(uint32_t a, uint32_t b);

#ifdef __cplusplus
}
#endif
#endif
