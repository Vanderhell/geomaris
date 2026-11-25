#ifndef GEOMARIS_INTERNAL_GEOMARIS_SECTOR_DISTANCE_U32_H
#define GEOMARIS_INTERNAL_GEOMARIS_SECTOR_DISTANCE_U32_H
#include <stdint.h>

/* Shortest unsigned distance on the uint32 phase ring; result is <= 2^31. */
uint32_t geomaris_sector_distance_u32(uint32_t a, uint32_t b);

#endif
