#include "geomaris/geomaris_approx_split_point_u32.h"
#include <stddef.h>

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-value) : (uint64_t)value;
}

static void segment_error(const int32_t *v, uint32_t first, uint32_t last,
                          uint64_t *max_num, uint32_t *max_den)
{
    uint32_t i, span = last - first;
    int64_t a = v[first], b = v[last];
    *max_num = 0u;
    *max_den = span;
    for (i = first; i <= last; ++i) {
        uint32_t t = i - first;
        int64_t residual = (int64_t)v[i] * span -
                           (a * (int64_t)(span - t) + b * (int64_t)t);
        uint64_t error = magnitude_i64(residual);
        if (error * (uint64_t)*max_den > *max_num * (uint64_t)span) {
            *max_num = error;
            *max_den = span;
        }
    }
}

bool geomaris_approx_split_point_u32(const int32_t *samples, uint32_t count,
                               uint32_t *split_index)
{
    uint32_t split, best_index = 0u, best_den = 1u;
    uint64_t best_num = 0u;
    bool have_best = false;
    if (samples == NULL || split_index == NULL || count < 3u || count > 256u) return false;
    for (split = 1u; split + 1u < count; ++split) {
        uint64_t ln, rn, candidate_num;
        uint32_t ld, rd, candidate_den;
        segment_error(samples, 0u, split, &ln, &ld);
        segment_error(samples, split, count - 1u, &rn, &rd);
        if (ln * (uint64_t)rd >= rn * (uint64_t)ld) {
            candidate_num = ln; candidate_den = ld;
        } else {
            candidate_num = rn; candidate_den = rd;
        }
        if (!have_best || candidate_num * (uint64_t)best_den <
                          best_num * (uint64_t)candidate_den) {
            best_num = candidate_num;
            best_den = candidate_den;
            best_index = split;
            have_best = true;
        }
    }
    *split_index = best_index;
    return true;
}
