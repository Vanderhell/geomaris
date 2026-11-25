#ifndef GEOMARIS_GEOMARIS_GEO_DELTA_LAT_Q_H
#define GEOMARIS_GEOMARIS_GEO_DELTA_LAT_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Exact north-positive delta (to - from) for valid Q16.16 latitude degrees.
 * Invalid latitude or null output fails without modifying output. */
bool geomaris_geo_delta_lat_q(int32_t from_lat_q16_16, int32_t to_lat_q16_16,
                        int32_t *delta_lat_q16_16);

#ifdef __cplusplus
}
#endif
#endif
