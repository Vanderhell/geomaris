#include "geomaris/geomaris_approx_segment_slope_q.h"
#include <stddef.h>

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-value) : (uint64_t)value;
}

bool geomaris_approx_segment_slope_q(int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                               unsigned fractional_bits, int32_t *slope_q)
{
    int64_t dx, dy;
    uint64_t numerator, denominator, quotient, remainder, limit;
    bool negative;
    if (slope_q == NULL || fractional_bits > 31u) return false;
    dx = (int64_t)x1 - (int64_t)x0;
    dy = (int64_t)y1 - (int64_t)y0;
    if (dx == 0) return false;
    negative = (dx < 0) != (dy < 0);
    denominator = magnitude_i64(dx);
    numerator = magnitude_i64(dy) << fractional_bits;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) ++quotient;
    limit = negative ? UINT64_C(2147483648) : (uint64_t)INT32_MAX;
    if (quotient > limit) return false;
    if (negative) {
        *slope_q = quotient == UINT64_C(2147483648) ? INT32_MIN : -(int32_t)quotient;
    } else {
        *slope_q = (int32_t)quotient;
    }
    return true;
}
