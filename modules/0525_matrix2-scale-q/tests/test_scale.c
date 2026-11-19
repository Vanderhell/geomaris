#include "pc_matrix2_scale_q.h"
#include "roundmath/one_pole_smoother_q.h"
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

static int64_t oracle_one(int32_t value, int32_t factor, uint8_t frac_bits)
{
    const int64_t product = (int64_t)value * factor;
    const int64_t denominator = INT64_C(1) << frac_bits;
    int64_t quotient = product / denominator;
    const int64_t remainder = product % denominator;
    const uint64_t magnitude_remainder = remainder < 0
                                             ? (uint64_t)(-remainder)
                                             : (uint64_t)remainder;
    if (frac_bits != 0u &&
        (magnitude_remainder * 2u > (uint64_t)denominator ||
         (magnitude_remainder * 2u == (uint64_t)denominator &&
          (quotient % 2) != 0))) {
        quotient += product < 0 ? -1 : 1;
    }
    return quotient;
}

static int oracle_scale(const pc_matrix2_q *input, int32_t factor, uint8_t frac_bits,
                        pc_matrix2_q *output)
{
    pc_matrix2_q tmp;
    size_t i;
    for (i = 0u; i < 4u; ++i) {
        const int64_t scaled = oracle_one(input->element[i], factor, frac_bits);
        if (scaled < INT32_MIN || scaled > INT32_MAX) return 0;
        tmp.element[i] = (int32_t)scaled;
    }
    *output = tmp;
    return 1;
}

static int equal(const pc_matrix2_q *a, const pc_matrix2_q *b)
{
    size_t i;
    for (i = 0u; i < 4u; ++i) if (a->element[i] != b->element[i]) return 0;
    return 1;
}

int main(void)
{
    const int32_t values[] = {INT32_MIN, INT32_MIN + 1, -3, -2, -1, 0, 1, 2, 3,
                              INT32_MAX - 1, INT32_MAX};
    const int32_t factors[] = {INT32_MIN, -65537, -65536, -32768, -3, -2, -1,
                               0, 1, 2, 3, 32768, 65535, 65536, 65537, INT32_MAX};
    pc_matrix2_q input = {{0, 0, 0, 0}}, expected = {{11, 22, 33, 44}}, actual;
    uint32_t seed = UINT32_C(0x5255CA1E), iteration;
    size_t slot, a, b;

    actual = expected;
    CHECK(!pc_matrix2_scale_q(NULL, 1, 0u, &actual) && equal(&actual, &expected));
    CHECK(!pc_matrix2_scale_q(&input, 1, 0u, NULL));
    CHECK(!pc_matrix2_scale_q(&input, 1, 32u, &actual) && equal(&actual, &expected));
    CHECK(!pc_matrix2_scale_q(&input, 1, UINT8_MAX, &actual) && equal(&actual, &expected));

    for (slot = 0u; slot < 4u; ++slot) {
        int32_t value, factor;
        for (value = -64; value <= 64; ++value) {
            for (factor = -64; factor <= 64; ++factor) {
                uint8_t frac;
                for (frac = 0u; frac <= 31u; ++frac) {
                    size_t k;
                    for (k = 0u; k < 4u; ++k) input.element[k] = 0;
                    input.element[slot] = value;
                    actual = expected;
                    CHECK(oracle_scale(&input, factor, frac, &expected));
                    CHECK(pc_matrix2_scale_q(&input, factor, frac, &actual));
                    CHECK(equal(&actual, &expected));
                    expected.element[0] = 11; expected.element[1] = 22;
                    expected.element[2] = 33; expected.element[3] = 44;
                }
            }
        }
    }

    for (slot = 0u; slot < 4u; ++slot) {
        for (a = 0u; a < sizeof(values) / sizeof(values[0]); ++a) {
            for (b = 0u; b < sizeof(factors) / sizeof(factors[0]); ++b) {
                uint8_t frac;
                for (frac = 0u; frac <= 31u; ++frac) {
                    size_t k;
                    for (k = 0u; k < 4u; ++k) input.element[k] = 0;
                    input.element[slot] = values[a];
                    actual = expected;
                    if (oracle_scale(&input, factors[b], frac, &expected)) {
                        CHECK(pc_matrix2_scale_q(&input, factors[b], frac, &actual));
                        CHECK(equal(&actual, &expected));
                    } else {
                        const pc_matrix2_q sentinel = {{11, 22, 33, 44}};
                        CHECK(!pc_matrix2_scale_q(&input, factors[b], frac, &actual));
                        CHECK(equal(&actual, &sentinel));
                    }
                    expected.element[0] = 11; expected.element[1] = 22;
                    expected.element[2] = 33; expected.element[3] = 44;
                }
            }
        }
    }

    for (iteration = 0u; iteration < 200000u; ++iteration) {
        int32_t factor = as_i32(next_u32(&seed));
        uint8_t frac = (uint8_t)(next_u32(&seed) % 32u);
        size_t k;
        int valid;
        for (k = 0u; k < 4u; ++k) input.element[k] = as_i32(next_u32(&seed));
        actual = expected;
        valid = oracle_scale(&input, factor, frac, &expected);
        CHECK(pc_matrix2_scale_q(&input, factor, frac, &actual) == (valid != 0));
        if (valid) {
            CHECK(equal(&actual, &expected));
            if (factor >= 0) {
                pc_matrix2_q previous = input, next;
                size_t k2;
                for (k2 = 0u; k2 < 4u; ++k2) previous.element[k2] = input.element[k2] == INT32_MIN ? INT32_MIN : input.element[k2] - 1;
                if (oracle_scale(&previous, factor, frac, &expected)) {
                    CHECK(pc_matrix2_scale_q(&previous, factor, frac, &next));
                    CHECK(next.element[0] <= actual.element[0]);
                }
                expected.element[0] = 11; expected.element[1] = 22;
                expected.element[2] = 33; expected.element[3] = 44;
            }
        } else {
            const pc_matrix2_q sentinel = {{11, 22, 33, 44}};
            CHECK(equal(&actual, &sentinel));
        }
        expected.element[0] = 11; expected.element[1] = 22;
        expected.element[2] = 33; expected.element[3] = 44;
    }

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint32_t alpha = next_u32(&seed) % 65537u;
        size_t k;
        for (k = 0u; k < 4u; ++k) input.element[k] = as_i32(next_u32(&seed));
        CHECK(pc_matrix2_scale_q(&input, (int32_t)alpha, 16u, &actual));
        for (k = 0u; k < 4u; ++k) {
            int32_t state = 0;
            CHECK(pc_one_pole_smoother_q(input.element[k], alpha, &state));
            CHECK(state == actual.element[k]);
        }
    }

    for (slot = 0u; slot < 4u; ++slot) {
        uint8_t frac;
        for (frac = 0u; frac <= 30u; ++frac) {
            const int32_t unity = (int32_t)(UINT32_C(1) << frac);
            for (a = 0u; a < sizeof(values) / sizeof(values[0]); ++a) input.element[slot] = values[a];
            {
                size_t k;
                for (k = 0u; k < 4u; ++k) input.element[k] = values[(k + slot) % (sizeof(values) / sizeof(values[0]))];
            }
            CHECK(pc_matrix2_scale_q(&input, unity, frac, &actual));
            CHECK(equal(&actual, &input));
        }
    }
    input = (pc_matrix2_q){{INT32_MIN, -7, 0, INT32_MAX}};
    CHECK(pc_matrix2_scale_q(&input, 1, 0u, &input));
    CHECK(input.element[0] == INT32_MIN && input.element[1] == -7 &&
          input.element[2] == 0 && input.element[3] == INT32_MAX);
    return 0;
}
