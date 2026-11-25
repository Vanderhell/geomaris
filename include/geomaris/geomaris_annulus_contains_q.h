#ifndef GEOMARIS_GEOMARIS_ANNULUS_CONTAINS_Q_H
#define GEOMARIS_GEOMARIS_ANNULUS_CONTAINS_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Exact inclusive 2D annulus membership for coordinates/radii in Q8.8.
 * Invalid radii (inner > outer) return false. */
bool geomaris_annulus_contains_q(int16_t x_q8_8, int16_t y_q8_8,
                           int16_t center_x_q8_8, int16_t center_y_q8_8,
                           uint16_t inner_radius_q8_8,
                           uint16_t outer_radius_q8_8);

#ifdef __cplusplus
}
#endif
#endif
