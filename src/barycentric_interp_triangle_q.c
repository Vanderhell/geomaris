#include "geomaris/geomaris_barycentric_interp_triangle_q.h"
#include <stddef.h>

static int64_t cross(int16_t ax, int16_t ay, int16_t bx, int16_t by,
                     int16_t px, int16_t py)
{
    int64_t dx1 = (int32_t)bx - ax;
    int64_t dy1 = (int32_t)by - ay;
    int64_t dx2 = (int32_t)px - ax;
    int64_t dy2 = (int32_t)py - ay;
    return dx1 * dy2 - dy1 * dx2;
}

bool geomaris_barycentric_interp_triangle_q(
    int16_t ax, int16_t ay, int16_t value_a_q15,
    int16_t bx, int16_t by, int16_t value_b_q15,
    int16_t cx, int16_t cy, int16_t value_c_q15,
    int16_t px, int16_t py, int16_t *value_q15)
{
    int64_t area, wa, wb, wc, weighted, quotient, remainder, magnitude;
    if (value_q15 == NULL) return false;
    area = cross(ax, ay, bx, by, cx, cy);
    if (area == 0) return false;
    wa = cross(bx, by, cx, cy, px, py);
    wb = cross(cx, cy, ax, ay, px, py);
    wc = cross(ax, ay, bx, by, px, py);
    if (area < 0) { area = -area; wa = -wa; wb = -wb; wc = -wc; }
    if (wa < 0 || wb < 0 || wc < 0) return false;
    weighted = wa * value_a_q15 + wb * value_b_q15 + wc * value_c_q15;
    quotient = weighted / area;
    remainder = weighted % area;
    magnitude = remainder < 0 ? -remainder : remainder;
    if (magnitude > area - magnitude ||
        (magnitude == area - magnitude && quotient % 2 != 0))
        quotient += weighted < 0 ? -1 : 1;
    *value_q15 = (int16_t)quotient;
    return true;
}
