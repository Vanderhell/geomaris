#include "geomaris/geomaris_geo_delta_lat_q.h"
#include <stddef.h>

bool geomaris_geo_delta_lat_q(int32_t from_lat_q16_16, int32_t to_lat_q16_16,
                        int32_t *delta_lat_q16_16)
{
    const int32_t limit = INT32_C(5898240);

    if ((delta_lat_q16_16 == NULL) ||
        (from_lat_q16_16 < -limit) || (from_lat_q16_16 > limit) ||
        (to_lat_q16_16 < -limit) || (to_lat_q16_16 > limit)) {
        return false;
    }

    *delta_lat_q16_16 = to_lat_q16_16 - from_lat_q16_16;
    return true;
}
