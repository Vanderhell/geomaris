#include "geomaris/geomaris_cross_track_error_q.h"
#include <stddef.h>

typedef struct { uint64_t hi, lo; } u128_pair;

static u128_pair mul_u64(uint64_t a, uint64_t b)
{
    const uint64_t a0 = (uint32_t)a, a1 = a >> 32;
    const uint64_t b0 = (uint32_t)b, b1 = b >> 32;
    const uint64_t p0 = a0 * b0, p1 = a0 * b1, p2 = a1 * b0;
    const uint64_t middle = (p0 >> 32) + (uint32_t)p1 + (uint32_t)p2;
    const u128_pair result = {
        a1 * b1 + (p1 >> 32) + (p2 >> 32) + (middle >> 32),
        (middle << 32) | (uint32_t)p0
    };
    return result;
}

static int compare_u128(u128_pair a, u128_pair b)
{
    if (a.hi != b.hi) return a.hi < b.hi ? -1 : 1;
    if (a.lo != b.lo) return a.lo < b.lo ? -1 : 1;
    return 0;
}

static u128_pair shift_left_two(u128_pair value)
{
    const u128_pair result = {
        (value.hi << 2) | (value.lo >> 62), value.lo << 2
    };
    return result;
}

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-(value + 1)) + 1u : (uint64_t)value;
}

bool geomaris_cross_track_error_q(int16_t ax, int16_t ay, int16_t bx, int16_t by,
                            int16_t px, int16_t py, int32_t *out)
{
    const int64_t dx = (int32_t)bx - (int32_t)ax;
    const int64_t dy = (int32_t)by - (int32_t)ay;
    const int64_t qx = (int32_t)px - (int32_t)ax;
    const int64_t qy = (int32_t)py - (int32_t)ay;
    const int64_t cross = dx * qy - dy * qx;
    const uint64_t norm2 = (uint64_t)(dx * dx) + (uint64_t)(dy * dy);
    const uint64_t cross_mag = magnitude_i64(cross);
    const u128_pair cross2 = mul_u64(cross_mag, cross_mag);
    uint32_t lo = 0u, hi = 131072u, rounded;
    int64_t signed_result;

    if (out == NULL || norm2 == 0u) return false;
    while (lo + 1u < hi) {
        const uint32_t mid = lo + (hi - lo) / 2u;
        const uint64_t mid2 = (uint64_t)mid * mid;
        if (compare_u128(mul_u64(mid2, norm2), cross2) <= 0) lo = mid;
        else hi = mid;
    }
    rounded = lo;
    {
        const uint64_t twice_mid_plus_one = (uint64_t)2u * lo + 1u;
        const uint64_t threshold_factor = twice_mid_plus_one * twice_mid_plus_one;
        const int relation = compare_u128(shift_left_two(cross2),
                                          mul_u64(norm2, threshold_factor));
        if (relation > 0 || (relation == 0 && (lo & 1u) != 0u)) ++rounded;
    }
    signed_result = cross < 0 ? -(int64_t)rounded : (int64_t)rounded;
    *out = (int32_t)signed_result;
    return true;
}
