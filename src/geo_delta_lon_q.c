#include "geomaris/geomaris_geo_delta_lon_q.h"

int32_t geomaris_geo_delta_lon_q(int32_t from_lon_q16_16,
                           int32_t to_lon_q16_16)
{
    const int64_t half_turn = INT64_C(11796480);
    const int64_t full_turn = INT64_C(23592960);
    int64_t delta = (int64_t)to_lon_q16_16 - (int64_t)from_lon_q16_16;
    int64_t remainder = (delta + half_turn) % full_turn;

    if (remainder < 0) {
        remainder += full_turn;
    }

    return (int32_t)(remainder - half_turn);
}
