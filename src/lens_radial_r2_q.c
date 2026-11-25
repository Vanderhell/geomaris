#include "geomaris/geomaris_lens_radial_r2_q.h"

#define Q30_ONE INT32_C(1073741824)

bool geomaris_lens_radial_r2_q(int32_t x_q1_30, int32_t y_q1_30,
                         uint64_t *r2_q2_60)
{
    int64_t x, y;
    uint64_t result;
    if (r2_q2_60 == 0 || x_q1_30 < -Q30_ONE || x_q1_30 > Q30_ONE ||
        y_q1_30 < -Q30_ONE || y_q1_30 > Q30_ONE) return false;
    x = x_q1_30;
    y = y_q1_30;
    result = (uint64_t)(x * x) + (uint64_t)(y * y);
    *r2_q2_60 = result;
    return true;
}
