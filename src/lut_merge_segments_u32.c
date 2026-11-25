#include "geomaris/geomaris_lut_merge_segments_u32.h"

static bool change(const uint32_t *x, const uint32_t *y, uint32_t i)
{
    int64_t left = ((int64_t)y[i] - (int64_t)y[i-1u]) * (int64_t)(x[i+1u]-x[i]);
    int64_t right = ((int64_t)y[i+1u] - (int64_t)y[i]) * (int64_t)(x[i]-x[i-1u]);
    return left != right;
}

bool geomaris_lut_merge_segments_u32(const uint32_t *x, const uint32_t *y, uint32_t count,
                               uint32_t *indices, uint32_t capacity, uint32_t *written)
{
    uint32_t i, needed, pos;
    if (written == 0) return false;
    if (count == 0u) { *written = 0u; return true; }
    if (x == 0 || y == 0 || indices == 0 || count > 65536u || x[0] > 65535u) return false;
    for (i = 1u; i < count; ++i)
        if (x[i] > 65535u || x[i] <= x[i-1u]) return false;
    needed = count == 1u ? 1u : 2u;
    for (i = 1u; i < count-1u; ++i) if (change(x, y, i)) ++needed;
    if (capacity < needed) return false;
    indices[0] = 0u;
    pos = 1u;
    for (i = 1u; i < count-1u; ++i) if (change(x, y, i)) indices[pos++] = i;
    if (count > 1u) indices[pos++] = count-1u;
    *written = pos;
    return true;
}
