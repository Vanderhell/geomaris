#include "geomaris/geomaris_lut_linear_error_i32.h"

bool geomaris_lut_linear_error_i32(const int32_t *samples, uint32_t count,
                             uint64_t *numerator)
{
    uint32_t i, span;
    uint64_t maximum = 0;
    if (samples == 0 || numerator == 0 || count < 2u || count > 65536u) return false;
    span = count - 1u;
    for (i = 1u; i < span; ++i) {
        int64_t err = (int64_t)samples[i] * (int64_t)span -
            ((int64_t)samples[0] * (int64_t)(span - i) +
             (int64_t)samples[span] * (int64_t)i);
        uint64_t magnitude = err < 0 ? (uint64_t)(-err) : (uint64_t)err;
        if (magnitude > maximum) maximum = magnitude;
    }
    *numerator = maximum;
    return true;
}
