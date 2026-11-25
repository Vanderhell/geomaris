#include "geomaris_internal/checked_add_i64.h"
#include <stddef.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static int16_t as_i16(uint32_t value)
{
    const uint32_t low = value & UINT32_C(0xffff);
    return low < UINT32_C(0x8000) ? (int16_t)low : (int16_t)((int32_t)low - 65536);
}

static int64_t oracle_trace(const int16_t matrix[9])
{
    return (int64_t)matrix[0] + (int64_t)matrix[4] + (int64_t)matrix[8];
}

static int compose_trace(const int16_t matrix[9], int64_t *trace)
{
    int64_t partial;
    return geomaris_checked_add_i64(matrix[0], matrix[4], &partial) &&
           geomaris_checked_add_i64(partial, matrix[8], trace);
}

int main(void)
{
    int16_t matrix[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    int16_t transposed[9];
    int64_t trace = INT64_C(777), expected;
    uint32_t seed = UINT32_C(0x5297ACE), iteration;
    const int16_t edges[] = {INT16_MIN, INT16_MIN + 1, -1, 0, 1,
                             INT16_MAX - 1, INT16_MAX};
    size_t position, i, j, k;

    CHECK(!geomaris_checked_add_i64(1, 2, NULL));

    for (position = 0u; position < 3u; ++position) {
        const size_t index = position * 4u;
        int32_t raw;
        for (raw = INT16_MIN; raw <= INT16_MAX; ++raw) {
            matrix[index] = (int16_t)raw;
            CHECK(compose_trace(matrix, &trace));
            CHECK(trace == oracle_trace(matrix));
        }
    }
    for (i = 0u; i < sizeof(edges) / sizeof(edges[0]); ++i)
        for (j = 0u; j < sizeof(edges) / sizeof(edges[0]); ++j)
            for (k = 0u; k < sizeof(edges) / sizeof(edges[0]); ++k) {
                matrix[0] = edges[i]; matrix[4] = edges[j]; matrix[8] = edges[k];
                CHECK(compose_trace(matrix, &trace) && trace == oracle_trace(matrix));
            }
    for (iteration = 0u; iteration < 250000u; ++iteration) {
        size_t r, c;
        for (i = 0u; i < 9u; ++i) matrix[i] = as_i16(next_u32(&seed));
        CHECK(compose_trace(matrix, &trace) && trace == oracle_trace(matrix));
        for (r = 0u; r < 3u; ++r)
            for (c = 0u; c < 3u; ++c) transposed[r * 3u + c] = matrix[c * 3u + r];
        CHECK(oracle_trace(matrix) == oracle_trace(transposed));
    }
    expected = oracle_trace(matrix);
    CHECK(expected >= -INT64_C(98304) && expected <= INT64_C(98301));
    return 0;
}
