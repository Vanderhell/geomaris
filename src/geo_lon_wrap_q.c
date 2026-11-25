#include "geomaris/geomaris_geo_lon_wrap_q.h"

int32_t geomaris_geo_lon_wrap_q(int32_t longitude_degrees_q16_16)
{
    const int64_t half_turn = INT64_C(11796480);
    const int64_t full_turn = INT64_C(23592960);
    int64_t shifted = (int64_t)longitude_degrees_q16_16 + half_turn;
    int64_t remainder = shifted % full_turn;

    if (remainder < 0) {
        remainder += full_turn;
    }

    return (int32_t)(remainder - half_turn);
}
