#include "geomaris_internal/geomaris_rotation_matrix3_compose_q.h"

#include "geomaris_internal/checked_add_i64.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

static int64_t round_q30_nearest_even(int64_t value)
{
    const uint64_t magnitude = value < 0 ? (uint64_t)(-(value + 1)) + 1u :
                                           (uint64_t)value;
    uint64_t quotient = magnitude >> 30;
    const uint64_t remainder = magnitude & ((UINT64_C(1) << 30) - 1u);
    const uint64_t half = UINT64_C(1) << 29;

    if (remainder > half || (remainder == half && (quotient & 1u) != 0u)) ++quotient;
    if (value >= 0) return (int64_t)quotient;
    if (quotient == (UINT64_C(1) << 63)) return INT64_MIN;
    return -(int64_t)quotient;
}

bool geomaris_rotation_matrix3_compose_q(const geomaris_matrix3_q *left,
                                   const geomaris_matrix3_q *right,
                                   geomaris_matrix3_q *output)
{
    geomaris_matrix3_q result;

    if (left == NULL || right == NULL || output == NULL) return false;

    for (unsigned row = 0; row < 3; ++row) {
        for (unsigned column = 0; column < 3; ++column) {
            int64_t dot = 0;
            for (unsigned k = 0; k < 3; ++k) {
                const int64_t product =
                    (int64_t)left->element[3u * row + k] * right->element[3u * k + column];
                if (!geomaris_checked_add_i64(dot, product, &dot)) return false;
            }
            const int64_t rounded = round_q30_nearest_even(dot);
            if (rounded < INT32_MIN || rounded > INT32_MAX) return false;
            result.element[3u * row + column] = (int32_t)rounded;
        }
    }

    *output = result;
    return true;
}
