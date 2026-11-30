#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <geomaris/geomaris_lut_linear_error_i32.h>

#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); return 1; } } while (0)

static uint32_t state = UINT32_C(0x934ac17d);
static uint32_t next_u32(void)
{
    uint32_t x = state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    state = x;
    return x;
}

static int32_t next_i32(void)
{
    return (int32_t)((int64_t)next_u32() - INT64_C(2147483648));
}

/* Independent form: (sample - first)*span - (last - first)*i. */
static uint64_t reference_error(const int32_t *samples, uint32_t count)
{
    uint32_t i, span = count - 1u;
    uint64_t maximum = 0u;
    int64_t endpoint_delta = (int64_t)samples[span] - (int64_t)samples[0];
    for (i = 1u; i < span; ++i) {
        int64_t sample_delta = (int64_t)samples[i] - (int64_t)samples[0];
        int64_t numerator = sample_delta * (int64_t)span - endpoint_delta * (int64_t)i;
        uint64_t magnitude = numerator < 0 ? (uint64_t)(-numerator) : (uint64_t)numerator;
        if (magnitude > maximum) maximum = magnitude;
    }
    return maximum;
}

int main(void)
{
    static int32_t samples[65536];
    uint32_t n, i, trial;
    uint64_t got, expected;

    /* Small-size full signed-range randomized differential corpus. */
    for (trial = 0u; trial < 100000u; ++trial) {
        n = 2u + next_u32() % 16u;
        for (i = 0u; i < n; ++i) samples[i] = next_i32();
        expected = reference_error(samples, n);
        got = UINT64_MAX;
        CHECK(geomaris_lut_linear_error_i32(samples, n, &got));
        CHECK(got == expected);
    }

    /* Large supported count and adversarial endpoint/sample patterns. */
    for (i = 0u; i < 65536u; ++i)
        samples[i] = (i & 1u) != 0u ? INT32_MIN : INT32_MAX;
    CHECK(geomaris_lut_linear_error_i32(samples, 65536u, &got));
    CHECK(got == reference_error(samples, 65536u));
    samples[0] = INT32_MIN; samples[1] = INT32_MAX; samples[2] = INT32_MIN;
    CHECK(geomaris_lut_linear_error_i32(samples, 3u, &got));
    CHECK(got == reference_error(samples, 3u));
    samples[0] = INT32_MAX; samples[1] = INT32_MIN; samples[2] = INT32_MAX;
    CHECK(geomaris_lut_linear_error_i32(samples, 3u, &got));
    CHECK(got == reference_error(samples, 3u));

    /* Invalid arguments preserve the caller's output. */
    got = UINT64_C(0x123456789abcdef0);
    CHECK(!geomaris_lut_linear_error_i32(NULL, 2u, &got));
    CHECK(got == UINT64_C(0x123456789abcdef0));
    CHECK(!geomaris_lut_linear_error_i32(samples, 2u, NULL));
    CHECK(!geomaris_lut_linear_error_i32(samples, 0u, &got));
    CHECK(!geomaris_lut_linear_error_i32(samples, 1u, &got));
    CHECK(!geomaris_lut_linear_error_i32(samples, 65537u, &got));
    CHECK(got == UINT64_C(0x123456789abcdef0));
    puts("PASS: 100000 seeded differential vectors and edge cases");
    return 0;
}
