#include "geomaris/geomaris_geo_bbox_contains_q.h"
#include <stddef.h>

int32_t geomaris_geo_lon_wrap_q(int32_t longitude_degrees_q16_16);

bool geomaris_geo_bbox_contains_q(int32_t latitude_q16_16,
                            int32_t longitude_q16_16,
                            int32_t south_q16_16,
                            int32_t north_q16_16,
                            int32_t west_q16_16,
                            int32_t east_q16_16)
{
    const int32_t latitude_limit = INT32_C(5898240);
    int32_t wrapped_lon;
    int32_t wrapped_west;
    int32_t wrapped_east;

    if ((latitude_q16_16 < -latitude_limit) ||
        (latitude_q16_16 > latitude_limit) ||
        (south_q16_16 < -latitude_limit) ||
        (south_q16_16 > latitude_limit) ||
        (north_q16_16 < -latitude_limit) ||
        (north_q16_16 > latitude_limit) ||
        (south_q16_16 > north_q16_16)) {
        return false;
    }

    wrapped_lon = geomaris_geo_lon_wrap_q(longitude_q16_16);
    wrapped_west = geomaris_geo_lon_wrap_q(west_q16_16);
    wrapped_east = geomaris_geo_lon_wrap_q(east_q16_16);
    if (wrapped_west <= wrapped_east) {
        return (latitude_q16_16 >= south_q16_16) &&
               (latitude_q16_16 <= north_q16_16) &&
               (wrapped_lon >= wrapped_west) && (wrapped_lon <= wrapped_east);
    }

    return (latitude_q16_16 >= south_q16_16) &&
           (latitude_q16_16 <= north_q16_16) &&
           ((wrapped_lon >= wrapped_west) || (wrapped_lon <= wrapped_east));
}
