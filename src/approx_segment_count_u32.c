#include "geomaris/geomaris_approx_segment_count_u32.h"

#include <stddef.h>

static bool segment_fits(const int32_t *samples, uint32_t first, uint32_t last,
                         uint32_t tolerance_q)
{
    uint32_t i;
    uint32_t span = last - first;
    int64_t a = samples[first];
    int64_t b = samples[last];
    uint64_t allowed = (uint64_t)tolerance_q * span;

    for (i = first + 1u; i < last; ++i) {
        uint32_t t = i - first;
        int64_t chord_num = a * (int64_t)(span - t) + b * (int64_t)t;
        int64_t residual_num = (int64_t)samples[i] * span - chord_num;
        uint64_t magnitude = residual_num < 0
                                 ? (uint64_t)(-residual_num)
                                 : (uint64_t)residual_num;
        if (magnitude > allowed) return false;
    }
    return true;
}

bool geomaris_approx_segment_count_u32(const int32_t *samples, uint32_t count,
                                 uint32_t tolerance_q,
                                 uint16_t *segment_count)
{
    uint16_t best[256];
    uint32_t end;
    uint16_t answer;

    if (samples == NULL || segment_count == NULL || count < 2u || count > 256u)
        return false;

    for (end = 0u; end < count; ++end) best[end] = UINT16_MAX;
    best[0] = 0u;
    for (end = 1u; end < count; ++end) {
        uint32_t first;
        for (first = 0u; first < end; ++first) {
            if (best[first] != UINT16_MAX &&
                segment_fits(samples, first, end, tolerance_q)) {
                uint16_t candidate = (uint16_t)(best[first] + 1u);
                if (candidate < best[end]) best[end] = candidate;
            }
        }
    }

    answer = best[count - 1u];
    *segment_count = answer;
    return true;
}
