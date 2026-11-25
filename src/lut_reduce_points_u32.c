#include "geomaris/geomaris_lut_reduce_points_u32.h"

bool geomaris_lut_reduce_points_u32(const uint32_t *values, uint32_t count,
                              uint32_t *indices, uint32_t capacity,
                              uint32_t *written)
{
    uint32_t i, needed, pos;
    if (written == 0) return false;
    if (count == 0u) { *written = 0u; return true; }
    if (values == 0 || indices == 0) return false;
    needed = count == 1u ? 1u : 2u;
    for (i = 1u; i < count-1u; ++i) {
        int64_t left = (int64_t)values[i] - (int64_t)values[i-1u];
        int64_t right = (int64_t)values[i+1u] - (int64_t)values[i];
        if (left != right) ++needed;
    }
    if (capacity < needed) return false;
    indices[0] = 0u;
    pos = 1u;
    for (i = 1u; i < count-1u; ++i) {
        int64_t left = (int64_t)values[i] - (int64_t)values[i-1u];
        int64_t right = (int64_t)values[i+1u] - (int64_t)values[i];
        if (left != right) indices[pos++] = i;
    }
    if (count > 1u) indices[pos++] = count-1u;
    *written = pos;
    return true;
}
