#ifndef GEOMARIS_INTERNAL_GEOMARIS_GEO_LON_WRAP_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_GEO_LON_WRAP_Q_H
#include <stdint.h>

/* Normalize signed east-positive Q16.16 degrees to [-180, 180). */
int32_t geomaris_geo_lon_wrap_q(int32_t longitude_degrees_q16_16);

#endif
