#ifndef GEOMARIS_GEOMARIS_GEO_BBOX_CONTAINS_Q_H
#define GEOMARIS_GEOMARIS_GEO_BBOX_CONTAINS_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Inclusive Q16.16 degree geographic box test. Longitudes are normalized
 * modulo 360 degrees; west > east after normalization crosses the antimeridian.
 * Equal west/east bounds denote one meridian. Invalid latitude bounds fail. */
bool geomaris_geo_bbox_contains_q(int32_t latitude_q16_16,
                            int32_t longitude_q16_16,
                            int32_t south_q16_16,
                            int32_t north_q16_16,
                            int32_t west_q16_16,
                            int32_t east_q16_16);

#ifdef __cplusplus
}
#endif
#endif
