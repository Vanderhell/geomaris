#include "geomaris/geomaris_matrix3_vector_q.h"
#include <limits.h>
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

static int32_t oracle_round(int64_t sum)
{
    const int negative = sum < 0;
    int64_t quotient = sum / INT64_C(32768);
    const int64_t remainder = sum % INT64_C(32768);
    const uint64_t magnitude_remainder = remainder < 0
                                             ? (uint64_t)(-remainder)
                                             : (uint64_t)remainder;
    if (magnitude_remainder * 2u > UINT64_C(32768) ||
        (magnitude_remainder * 2u == UINT64_C(32768) && quotient % 2 != 0))
        quotient += negative ? -1 : 1;
    return (int32_t)quotient;
}

static void oracle_product(const geomaris_matrix3_q15 *matrix, const int16_t vector[3], int32_t out[3])
{
    size_t row, col;
    for (row = 0u; row < 3u; ++row) {
        int64_t sum = 0;
        for (col = 0u; col < 3u; ++col)
            sum += (int64_t)matrix->element[row * 3u + col] * vector[col];
        out[row] = oracle_round(sum);
    }
}

static int equal3(const int32_t a[3], const int32_t b[3])
{
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

int main(void)
{
    geomaris_matrix3_q15 matrix = {{0, 0, 0, 0, 0, 0, 0, 0, 0}};
    geomaris_matrix3_q15 swapped;
    int16_t vector[3] = {0, 0, 0};
    int32_t actual[3] = {111, 222, 333}, expected[3];
    const int32_t sentinel[3] = {111, 222, 333};
    const int16_t small_vectors[] = {-16384, -3, -1, 0, 1, 3, 16384};
    uint32_t seed = UINT32_C(0x5307EC), iteration;
    size_t row, col, a, b, c, x, y, z, slot;

    CHECK(!geomaris_matrix3_vector_q(NULL, vector, actual));
    CHECK(equal3(actual, sentinel));
    CHECK(!geomaris_matrix3_vector_q(&matrix, NULL, actual));
    CHECK(equal3(actual, sentinel));
    CHECK(!geomaris_matrix3_vector_q(&matrix, vector, NULL));
    CHECK(equal3(actual, sentinel));
    matrix = (geomaris_matrix3_q15){{INT16_MIN, INT16_MIN, INT16_MIN,
                               INT16_MIN, INT16_MIN, INT16_MIN,
                               INT16_MIN, INT16_MIN, INT16_MIN}};
    vector[0] = INT16_MIN; vector[1] = INT16_MIN; vector[2] = INT16_MIN;
    CHECK(geomaris_matrix3_vector_q(&matrix, vector, actual));
    CHECK(actual[0] == 98304 && actual[1] == 98304 && actual[2] == 98304);
    matrix = (geomaris_matrix3_q15){{1, 0, 0, 3, 0, 0, -3, 0, 0}};
    vector[0] = 16384; vector[1] = 0; vector[2] = 0;
    CHECK(geomaris_matrix3_vector_q(&matrix, vector, actual));
    CHECK(actual[0] == 0 && actual[1] == 2 && actual[2] == -2);

    for (row = 0u; row < 3u; ++row) {
        for (a = 0u; a < 7u; ++a)
            for (b = 0u; b < 7u; ++b)
                for (c = 0u; c < 7u; ++c)
                    for (x = 0u; x < 7u; ++x)
                        for (y = 0u; y < 7u; ++y)
                            for (z = 0u; z < 7u; ++z) {
                                size_t k;
                                for (k = 0u; k < 9u; ++k) matrix.element[k] = 0;
                                matrix.element[row * 3u] = (int16_t)((int32_t)a - 3);
                                matrix.element[row * 3u + 1u] = (int16_t)((int32_t)b - 3);
                                matrix.element[row * 3u + 2u] = (int16_t)((int32_t)c - 3);
                                vector[0] = small_vectors[x]; vector[1] = small_vectors[y]; vector[2] = small_vectors[z];
                                oracle_product(&matrix, vector, expected);
                                CHECK(geomaris_matrix3_vector_q(&matrix, vector, actual));
                                CHECK(equal3(actual, expected));
                            }
    }

    for (slot = 0u; slot < 9u; ++slot) {
        int32_t raw;
        const size_t input_row = slot / 3u, input_column = slot % 3u;
        for (raw = INT16_MIN; raw <= INT16_MAX; ++raw) {
            size_t k;
            for (k = 0u; k < 9u; ++k) matrix.element[k] = 0;
            matrix.element[slot] = (int16_t)raw;
            vector[0] = 0; vector[1] = 0; vector[2] = 0;
            vector[input_column] = INT16_C(16384);
            oracle_product(&matrix, vector, expected);
            CHECK(geomaris_matrix3_vector_q(&matrix, vector, actual));
            CHECK(equal3(actual, expected));
            CHECK(actual[input_row] == oracle_round((int64_t)raw * INT64_C(16384)));
        }
    }

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        for (slot = 0u; slot < 9u; ++slot) matrix.element[slot] = as_i16(next_u32(&seed));
        for (col = 0u; col < 3u; ++col) vector[col] = as_i16(next_u32(&seed));
        oracle_product(&matrix, vector, expected);
        CHECK(geomaris_matrix3_vector_q(&matrix, vector, actual) && equal3(actual, expected));
        {
            int16_t zero[3] = {0, 0, 0};
            const int32_t zero_out[3] = {0, 0, 0};
            CHECK(geomaris_matrix3_vector_q(&matrix, zero, actual) && equal3(actual, zero_out));
        }
        for (col = 0u; col < 3u; ++col) {
            swapped.element[col] = matrix.element[3u + col];
            swapped.element[3u + col] = matrix.element[col];
            swapped.element[6u + col] = matrix.element[6u + col];
        }
        CHECK(geomaris_matrix3_vector_q(&swapped, vector, actual));
        CHECK(actual[0] == expected[1] && actual[1] == expected[0] && actual[2] == expected[2]);
    }
    return 0;
}
