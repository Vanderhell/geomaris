#include "geomaris/geomaris_sector_distance_u32.h"

uint32_t geomaris_sector_distance_u32(uint32_t a, uint32_t b)
{
    uint32_t forward = b - a;
    uint32_t backward = a - b;

    return (forward < backward) ? forward : backward;
}
