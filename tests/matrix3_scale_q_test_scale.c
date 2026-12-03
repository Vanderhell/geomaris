#include "geomaris/geomaris_matrix3_scale_q.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *s)
{
    *s = *s * UINT32_C(1664525) + UINT32_C(1013904223);
    return *s;
}

static int32_t as_i32(uint32_t x)
{
    return x <= (uint32_t)INT32_MAX ? (int32_t)x : (int32_t)((int64_t)x - INT64_C(4294967296));
}

static int16_t as_i16(uint32_t x)
{
    int32_t value = (int32_t)(x & UINT32_C(0xffff));
    if (value >= 32768) value -= 65536;
    return (int16_t)value;
}

static int64_t oracle_one(int16_t value, int32_t factor, uint8_t frac)
{
    const int64_t product = (int64_t)value * factor;
    const int negative = product < 0;
    const uint64_t magnitude = negative
        ? (uint64_t)(-(product + 1)) + UINT64_C(1)
        : (uint64_t)product;
    uint64_t quotient = magnitude >> frac;
    if (frac != 0u) {
        const uint64_t mask = (UINT64_C(1) << frac) - UINT64_C(1);
        const uint64_t remainder = magnitude & mask;
        const uint64_t half = UINT64_C(1) << (frac - 1u);
        if (remainder > half || (remainder == half && (quotient & UINT64_C(1)) != 0u))
            ++quotient;
    }
    return negative ? -(int64_t)quotient : (int64_t)quotient;
}

static int oracle(const geomaris_matrix3_q15 *a, int32_t factor, uint8_t frac, geomaris_matrix3_q15 *out)
{
    geomaris_matrix3_q15 tmp;
    size_t i;
    for (i = 0u; i < 9u; ++i) {
        const int64_t v = oracle_one(a->element[i], factor, frac);
        if (v < INT16_MIN || v > INT16_MAX) return 0;
        tmp.element[i] = (int16_t)v;
    }
    *out = tmp;
    return 1;
}

static int equal(const geomaris_matrix3_q15 *a, const geomaris_matrix3_q15 *b)
{
    size_t i;
    for (i = 0u; i < 9u; ++i) if (a->element[i] != b->element[i]) return 0;
    return 1;
}

int main(void)
{
    static const int32_t factors[] = {INT32_MIN, -65537, -65536, -32769, -32768, -3, -2, -1,
                                      0, 1, 2, 3, 32767, 32768, 65535, 65536, INT32_MAX};
    static const int16_t edges[] = {INT16_MIN, -32767, -3, -2, -1, 0, 1, 2, 3, 32766, INT16_MAX};
    geomaris_matrix3_q15 a = {{0,0,0,0,0,0,0,0,0}};
    geomaris_matrix3_q15 expected = {{11,22,33,44,55,66,77,88,99}}, actual;
    uint32_t seed = UINT32_C(0x53271), iteration;
    size_t slot, k, f;
    uint8_t frac;

    actual = expected;
    CHECK(!geomaris_matrix3_scale_q(NULL, 1, 0u, &actual) && equal(&actual, &expected));
    CHECK(!geomaris_matrix3_scale_q(&a, 1, 0u, NULL));
    CHECK(!geomaris_matrix3_scale_q(&a, 1, 32u, &actual) && equal(&actual, &expected));
    CHECK(!geomaris_matrix3_scale_q(&a, 1, UINT8_MAX, &actual) && equal(&actual, &expected));

    /* MSVC Release regression: signed negative product must retain sign. */
    a = (geomaris_matrix3_q15){{INT16_MIN,0,0,0,0,0,0,0,0}};
    CHECK(geomaris_matrix3_scale_q(&a, 1, 1u, &actual));
    CHECK(actual.element[0] == -16384);
    CHECK(actual.element[1] == 0 && actual.element[8] == 0);

    /* Every raw int16 value at every slot, across endpoint and Q15 unity factors. */
    for (slot = 0u; slot < 9u; ++slot) {
        int32_t v;
        for (v = INT16_MIN; v <= INT16_MAX; ++v) {
            for (k = 0u; k < 9u; ++k) a.element[k] = 0;
            a.element[slot] = (int16_t)v;
            for (f = 0u; f < 5u; ++f) {
                const int32_t factor = (int32_t[]){0, 1, 16384, 32767, -32768}[f];
                const uint8_t fb = (uint8_t[]){0u, 1u, 15u, 15u, 15u}[f];
                int valid;
                actual = expected;
                valid = oracle(&a, factor, fb, &expected);
                CHECK(geomaris_matrix3_scale_q(&a, factor, fb, &actual) == (valid != 0));
                if (valid) CHECK(equal(&actual, &expected)); else CHECK(equal(&actual, &(geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}}));
                expected = (geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}};
            }
        }
    }

    /* Tie parity/sign, endpoint factors and overflow at every slot. */
    for (slot = 0u; slot < 9u; ++slot) {
        for (k = 0u; k < sizeof edges / sizeof edges[0]; ++k) {
            for (f = 0u; f < sizeof factors / sizeof factors[0]; ++f) {
                for (frac = 0u; frac <= 31u; ++frac) {
                    size_t q;
                    int valid;
                    for (q = 0u; q < 9u; ++q) a.element[q] = 0;
                    a.element[slot] = edges[k]; actual = expected;
                    valid = oracle(&a, factors[f], frac, &expected);
                    CHECK(geomaris_matrix3_scale_q(&a, factors[f], frac, &actual) == (valid != 0));
                    if (valid) CHECK(equal(&actual, &expected)); else CHECK(equal(&actual, &(geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}}));
                    expected = (geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}};
                }
            }
        }
    }

    for (iteration = 0u; iteration < 200000u; ++iteration) {
        int valid;
        int32_t factor = as_i32(next_u32(&seed));
        frac = (uint8_t)(next_u32(&seed) % 32u);
        for (k = 0u; k < 9u; ++k) a.element[k] = as_i16(next_u32(&seed));
        actual = expected; valid = oracle(&a, factor, frac, &expected);
        CHECK(geomaris_matrix3_scale_q(&a, factor, frac, &actual) == (valid != 0));
        if (valid) CHECK(equal(&actual, &expected)); else CHECK(equal(&actual, &(geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}}));
        expected = (geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}};
    }
    a = (geomaris_matrix3_q15){{-2,-1,0,1,2,3,-3,32767,-32768}};
    CHECK(oracle(&a, 16384, 15u, &expected));
    CHECK(geomaris_matrix3_scale_q(&a, 16384, 15u, &a) && equal(&a, &expected));
    return 0;
}
