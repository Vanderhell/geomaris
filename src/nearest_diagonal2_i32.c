#include "geomaris/geomaris_nearest_diagonal2_i32.h"
#include <stddef.h>

bool geomaris_nearest_diagonal2_i32(int32_t dx, int32_t dy, uint8_t *out)
{
    uint8_t direction;
    if (out == NULL || (dx == 0 && dy == 0)) return false;
    if (dx == 0) direction = dy > 0 ? 1u : 3u;
    else if (dy == 0) direction = dx > 0 ? 0u : 2u;
    else if (dx > 0) direction = dy > 0 ? 0u : 3u;
    else direction = dy > 0 ? 1u : 2u;
    *out = direction;
    return true;
}
