#ifndef GEOMARIS_GEOMARIS_GEO_BBOX_OVERLAP_Q_H
#define GEOMARIS_GEOMARIS_GEO_BBOX_OVERLAP_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Inclusive Q16.16 geographic box overlap. Longitudes normalize to
 * [-180,180); west > east crosses antimeridian. Invalid latitude bounds fail. */
bool geomaris_geo_bbox_overlap_q(int32_t a_south_q16_16, int32_t a_north_q16_16,
                           int32_t a_west_q16_16, int32_t a_east_q16_16,
                           int32_t b_south_q16_16, int32_t b_north_q16_16,
                           int32_t b_west_q16_16, int32_t b_east_q16_16);

#ifdef __cplusplus
}
#endif
#endif
