#include "geomaris/geomaris_angle_distance_q.h"

#include <stdint.h>

bool geomaris_angle_distance_q(int32_t a_q16, int32_t b_q16, uint32_t *distance_q16)
{
    int64_t difference;
    int64_t remainder;
    int64_t signed_distance;

    if (distance_q16 == 0) {
        return false;
    }

    difference = (int64_t)a_q16 - (int64_t)b_q16;
    remainder = (difference + INT64_C(205887)) % INT64_C(411775);
    if (remainder < 0) {
        remainder += INT64_C(411775);
    }
    signed_distance = remainder - INT64_C(205887);
    *distance_q16 = (uint32_t)(signed_distance < 0 ? -signed_distance : signed_distance);
    return true;
}
