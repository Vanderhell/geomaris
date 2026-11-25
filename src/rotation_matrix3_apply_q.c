#include "geomaris_internal/geomaris_rotation_matrix3_apply_q.h"

#include "geomaris_internal/checked_add_i64.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define Q30_FRACTION_BITS 30u

static int64_t round_q30_nearest_even(int64_t value)
{
    const uint64_t magnitude = value < 0 ? (uint64_t)(-(value + 1)) + 1u :
                                           (uint64_t)value;
    uint64_t quotient = magnitude >> Q30_FRACTION_BITS;
    const uint64_t remainder = magnitude & ((UINT64_C(1) << Q30_FRACTION_BITS) - 1u);
    const uint64_t half = UINT64_C(1) << (Q30_FRACTION_BITS - 1u);

    if (remainder > half || (remainder == half && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    if (value >= 0) return (int64_t)quotient;
    if (quotient == (UINT64_C(1) << 63)) return INT64_MIN;
    return -(int64_t)quotient;
}

bool geomaris_rotation_matrix3_apply_q(const geomaris_matrix3_q *matrix_q1_30,
                                 const int32_t vector_q1_30[3],
                                 int32_t output_q1_30[3])
{
    int32_t point[3];
    int32_t result[3];

    if (matrix_q1_30 == NULL || vector_q1_30 == NULL || output_q1_30 == NULL) {
        return false;
    }

    point[0] = vector_q1_30[0];
    point[1] = vector_q1_30[1];
    point[2] = vector_q1_30[2];

    for (unsigned row = 0; row < 3; ++row) {
        int64_t dot = 0;
        for (unsigned column = 0; column < 3; ++column) {
            const int64_t product =
                (int64_t)matrix_q1_30->element[3u * row + column] * point[column];
            if (!geomaris_checked_add_i64(dot, product, &dot)) return false;
        }

        const int64_t rounded = round_q30_nearest_even(dot);
        if (rounded < INT32_MIN || rounded > INT32_MAX) return false;
        result[row] = (int32_t)rounded;
    }

    output_q1_30[0] = result[0];
    output_q1_30[1] = result[1];
    output_q1_30[2] = result[2];
    return true;
}
