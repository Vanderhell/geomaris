#include "geomaris/geomaris_geo_bbox_overlap_q.h"
#include <stddef.h>

int32_t geomaris_geo_lon_wrap_q(int32_t longitude_degrees_q16_16);

static bool longitude_segments_overlap(int32_t a_west, int32_t a_east,
                                       int32_t b_west, int32_t b_east)
{
    const int32_t half_turn = INT32_C(11796480);
    int32_t a_west_wrapped = geomaris_geo_lon_wrap_q(a_west);
    int32_t a_east_wrapped = geomaris_geo_lon_wrap_q(a_east);
    int32_t b_west_wrapped = geomaris_geo_lon_wrap_q(b_west);
    int32_t b_east_wrapped = geomaris_geo_lon_wrap_q(b_east);
    bool a_crosses = a_west_wrapped > a_east_wrapped;
    bool b_crosses = b_west_wrapped > b_east_wrapped;
    int32_t a_west_parts[2];
    int32_t a_east_parts[2];
    int32_t b_west_parts[2];
    int32_t b_east_parts[2];
    size_t a_count;
    size_t b_count;
    size_t i;
    size_t j;

    if (a_crosses) {
        a_west_parts[0] = a_west_wrapped;
        a_east_parts[0] = half_turn - 1;
        a_west_parts[1] = -half_turn;
        a_east_parts[1] = a_east_wrapped;
        a_count = 2u;
    } else {
        a_west_parts[0] = a_west_wrapped;
        a_east_parts[0] = a_east_wrapped;
        a_count = 1u;
    }

    if (b_crosses) {
        b_west_parts[0] = b_west_wrapped;
        b_east_parts[0] = half_turn - 1;
        b_west_parts[1] = -half_turn;
        b_east_parts[1] = b_east_wrapped;
        b_count = 2u;
    } else {
        b_west_parts[0] = b_west_wrapped;
        b_east_parts[0] = b_east_wrapped;
        b_count = 1u;
    }

    for (i = 0u; i < a_count; ++i) {
        for (j = 0u; j < b_count; ++j) {
            if ((a_west_parts[i] <= b_east_parts[j]) &&
                (b_west_parts[j] <= a_east_parts[i])) {
                return true;
            }
        }
    }
    return false;
}

bool geomaris_geo_bbox_overlap_q(int32_t a_south_q16_16, int32_t a_north_q16_16,
                           int32_t a_west_q16_16, int32_t a_east_q16_16,
                           int32_t b_south_q16_16, int32_t b_north_q16_16,
                           int32_t b_west_q16_16, int32_t b_east_q16_16)
{
    const int32_t latitude_limit = INT32_C(5898240);

    if ((a_south_q16_16 < -latitude_limit) ||
        (a_south_q16_16 > latitude_limit) ||
        (a_north_q16_16 < -latitude_limit) ||
        (a_north_q16_16 > latitude_limit) ||
        (b_south_q16_16 < -latitude_limit) ||
        (b_south_q16_16 > latitude_limit) ||
        (b_north_q16_16 < -latitude_limit) ||
        (b_north_q16_16 > latitude_limit) ||
        (a_south_q16_16 > a_north_q16_16) ||
        (b_south_q16_16 > b_north_q16_16)) {
        return false;
    }

    if ((a_south_q16_16 > b_north_q16_16) ||
        (b_south_q16_16 > a_north_q16_16)) {
        return false;
    }

    return longitude_segments_overlap(a_west_q16_16, a_east_q16_16,
                                      b_west_q16_16, b_east_q16_16);
}
