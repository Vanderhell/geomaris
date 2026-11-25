#include "geomaris_internal/checked_add_i64.h"
#include "geomaris_internal/matrix2_q.h"
#include "geomaris_internal/matrix2_transpose_q.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static int32_t as_i32(uint32_t value)
{
    return value <= (uint32_t)INT32_MAX
               ? (int32_t)value
               : (int32_t)((int64_t)value - INT64_C(4294967296));
}

static int64_t oracle_trace(const geomaris_matrix2_q *matrix)
{
    return (int64_t)matrix->element[0] + (int64_t)matrix->element[3];
}

int main(void)
{
    geomaris_matrix2_q matrix = {{0, 0, 0, 0}}, transposed;
    int64_t result = INT64_C(12345);
    uint32_t seed = UINT32_C(0x5247ACE);
    int32_t a, d;
    uint32_t i;
    const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1,
                            INT32_MAX - 1, INT32_MAX};
    size_t x, y;

    CHECK(geomaris_checked_add_i64((int64_t)INT32_MIN, (int64_t)INT32_MIN, &result));
    CHECK(result == INT64_C(-4294967296));
    CHECK(geomaris_checked_add_i64((int64_t)INT32_MAX, (int64_t)INT32_MAX, &result));
    CHECK(result == INT64_C(4294967294));
    CHECK(!geomaris_checked_add_i64(1, 2, NULL));

    for (a = -512; a <= 512; ++a) {
        for (d = -512; d <= 512; ++d) {
            matrix = (geomaris_matrix2_q){{a, 7, -9, d}};
            CHECK(geomaris_checked_add_i64((int64_t)matrix.element[0], matrix.element[3], &result));
            CHECK(result == oracle_trace(&matrix));
        }
    }
    for (x = 0u; x < sizeof(edge) / sizeof(edge[0]); ++x) {
        for (y = 0u; y < sizeof(edge) / sizeof(edge[0]); ++y) {
            matrix = (geomaris_matrix2_q){{edge[x], 5, -8, edge[y]}};
            CHECK(geomaris_checked_add_i64((int64_t)matrix.element[0], matrix.element[3], &result));
            CHECK(result == oracle_trace(&matrix));
        }
    }
    for (i = 0u; i < 250000u; ++i) {
        size_t k;
        for (k = 0u; k < 4u; ++k) matrix.element[k] = as_i32(next_u32(&seed));
        CHECK(geomaris_checked_add_i64((int64_t)matrix.element[0], matrix.element[3], &result));
        CHECK(result == oracle_trace(&matrix));
        CHECK(geomaris_matrix2_transpose_q(&matrix, &transposed));
        CHECK(oracle_trace(&matrix) == oracle_trace(&transposed));
    }
    return 0;
}
