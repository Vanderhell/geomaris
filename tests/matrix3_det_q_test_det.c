#include <geomaris/geomaris_matrix3_det_q.h>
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

static int64_t oracle_det(const geomaris_matrix3_q15 *m)
{
    return (int64_t)m->element[0] * m->element[4] * m->element[8]
         + (int64_t)m->element[1] * m->element[5] * m->element[6]
         + (int64_t)m->element[2] * m->element[3] * m->element[7]
         - (int64_t)m->element[2] * m->element[4] * m->element[6]
         - (int64_t)m->element[1] * m->element[3] * m->element[8]
         - (int64_t)m->element[0] * m->element[5] * m->element[7];
}

static void swap_rows_0_1(const geomaris_matrix3_q15 *m, geomaris_matrix3_q15 *out)
{
    size_t c;
    for (c = 0u; c < 3u; ++c) {
        out->element[c] = m->element[3u + c];
        out->element[3u + c] = m->element[c];
        out->element[6u + c] = m->element[6u + c];
    }
}

int main(void)
{
    geomaris_matrix3_q15 matrix = {{0, 1, 2, 3, 4, 5, 6, 7, 8}}, transformed;
    int64_t actual = INT64_C(1234567);
    uint32_t seed = UINT32_C(0x528DE7), iteration;
    size_t slot;

    CHECK(!geomaris_matrix3_det_q(NULL, &actual) && actual == INT64_C(1234567));
    CHECK(!geomaris_matrix3_det_q(&matrix, NULL));
    matrix = (geomaris_matrix3_q15){{INT16_MIN, 0, 0, 0, INT16_MIN, 0, 0, 0, INT16_MIN}};
    CHECK(geomaris_matrix3_det_q(&matrix, &actual) && actual == -INT64_C(35184372088832));
    matrix = (geomaris_matrix3_q15){{INT16_MAX, 0, 0, 0, INT16_MAX, 0, 0, 0, INT16_MAX}};
    CHECK(geomaris_matrix3_det_q(&matrix, &actual));
    CHECK(actual == INT64_C(32767) * 32767 * 32767);
    matrix = (geomaris_matrix3_q15){{1, 2, 3, 1, 2, 3, 4, 5, 6}};
    CHECK(geomaris_matrix3_det_q(&matrix, &actual) && actual == 0);

    for (slot = 0u; slot < 9u; ++slot) {
        int32_t raw;
        matrix = (geomaris_matrix3_q15){{1, -2, 3, -4, 5, -6, 7, -8, 9}};
        for (raw = INT16_MIN; raw <= INT16_MAX; ++raw) {
            matrix.element[slot] = (int16_t)raw;
            CHECK(geomaris_matrix3_det_q(&matrix, &actual));
            CHECK(actual == oracle_det(&matrix));
        }
    }

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        size_t i;
        int64_t expected;
        for (i = 0u; i < 9u; ++i) matrix.element[i] = as_i16(next_u32(&seed));
        expected = oracle_det(&matrix);
        CHECK(geomaris_matrix3_det_q(&matrix, &actual) && actual == expected);
        swap_rows_0_1(&matrix, &transformed);
        CHECK(geomaris_matrix3_det_q(&transformed, &actual) && actual == -expected);
        for (i = 0u; i < 3u; ++i) {
            transformed.element[i] = matrix.element[i];
            transformed.element[3u + i] = matrix.element[i];
            transformed.element[6u + i] = matrix.element[6u + i];
        }
        CHECK(geomaris_matrix3_det_q(&transformed, &actual) && actual == 0);
        for (i = 0u; i < 3u; ++i)
            for (slot = 0u; slot < 3u; ++slot)
                transformed.element[i * 3u + slot] = matrix.element[slot * 3u + i];
        CHECK(geomaris_matrix3_det_q(&transformed, &actual) && actual == expected);
    }
    return 0;
}
