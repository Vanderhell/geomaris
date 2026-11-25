#include "geomaris/geomaris_matrix2_condition_hint_q.h"
#include <stddef.h>

static uint64_t abs_i32(int32_t value)
{
    return value < 0 ? (uint64_t)(-(int64_t)value) : (uint64_t)value;
}

static int16_t normalize_pow2(int32_t value, unsigned shift)
{
    const bool negative = value < 0;
    const uint64_t magnitude = abs_i32(value);
    const uint64_t quotient = magnitude >> shift;
    return negative ? (int16_t)-(int32_t)quotient : (int16_t)quotient;
}

bool geomaris_matrix2_condition_hint_q(const geomaris_matrix2_q *matrix, uint16_t *hint_q16)
{
    int16_t q[4];
    uint64_t maximum = 0u, norm, numerator, quotient, remainder;
    unsigned shift = 0u;
    int64_t determinant;
    size_t i;
    if (matrix == NULL || hint_q16 == NULL) return false;
    for (i = 0u; i < 4u; ++i) {
        const uint64_t magnitude = abs_i32(matrix->element[i]);
        if (magnitude > maximum) maximum = magnitude;
    }
    if (maximum == 0u) { *hint_q16 = 0u; return true; }
    while ((maximum >> shift) > UINT64_C(32767)) ++shift;
    for (i = 0u; i < 4u; ++i) q[i] = normalize_pow2(matrix->element[i], shift);
    determinant = (int64_t)q[0] * q[3] - (int64_t)q[1] * q[2];
    norm = (uint64_t)((int32_t)q[0] * q[0]) + (uint64_t)((int32_t)q[1] * q[1]) +
           (uint64_t)((int32_t)q[2] * q[2]) + (uint64_t)((int32_t)q[3] * q[3]);
    if (determinant < 0) determinant = -determinant;
    numerator = (uint64_t)determinant * UINT64_C(65536);
    quotient = numerator / norm;
    remainder = numerator % norm;
    if (remainder > norm - remainder ||
        (remainder == norm - remainder && (quotient & UINT64_C(1)) != 0u)) ++quotient;
    *hint_q16 = (uint16_t)quotient;
    return true;
}
