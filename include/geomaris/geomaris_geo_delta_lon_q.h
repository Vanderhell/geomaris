#ifndef GEOMARIS_GEOMARIS_GEO_DELTA_LON_Q_H
#define GEOMARIS_GEOMARIS_GEO_DELTA_LON_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* Shortest east-positive longitude delta in Q16.16 degrees, [-180,180).
 * Any int32 longitude codes are accepted; antipode maps to -180 degrees. */
int32_t geomaris_geo_delta_lon_q(int32_t from_lon_q16_16,
                           int32_t to_lon_q16_16);

#ifdef __cplusplus
}
#endif
#endif
