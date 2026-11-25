#include "geomaris/geomaris_annulus_contains_q.h"

bool geomaris_annulus_contains_q(int16_t x_q8_8, int16_t y_q8_8,
                           int16_t center_x_q8_8, int16_t center_y_q8_8,
                           uint16_t inner_radius_q8_8,
                           uint16_t outer_radius_q8_8)
{
    int32_t dx;
    int32_t dy;
    uint64_t ux;
    uint64_t uy;
    uint64_t distance_squared;
    uint64_t inner_squared;
    uint64_t outer_squared;

    if (inner_radius_q8_8 > outer_radius_q8_8) {
        return false;
    }

    dx = (int32_t)x_q8_8 - (int32_t)center_x_q8_8;
    dy = (int32_t)y_q8_8 - (int32_t)center_y_q8_8;
    ux = (uint64_t)(dx < 0 ? -dx : dx);
    uy = (uint64_t)(dy < 0 ? -dy : dy);
    distance_squared = (ux * ux) + (uy * uy);
    inner_squared = (uint64_t)inner_radius_q8_8 * (uint64_t)inner_radius_q8_8;
    outer_squared = (uint64_t)outer_radius_q8_8 * (uint64_t)outer_radius_q8_8;

    return (distance_squared >= inner_squared) &&
           (distance_squared <= outer_squared);
}
