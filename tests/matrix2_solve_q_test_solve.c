#include <geomaris/geomaris_matrix2_solve_q.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static int32_t as_q15(uint32_t value)
{
    const uint32_t low = value & UINT32_C(0xffff);
    return low < UINT32_C(0x8000) ? (int32_t)low : (int32_t)low - 65536;
}

static int in_q15(int32_t value)
{
    return value >= -32768 && value <= 32767;
}

static int round_ratio_oracle(int64_t numerator, int64_t denominator, int32_t *out)
{
    const int negative = (numerator < 0) != (denominator < 0);
    const uint64_t denominator_magnitude = denominator < 0
                                               ? (uint64_t)(-denominator)
                                               : (uint64_t)denominator;
    int64_t quotient;
    int64_t remainder;
    uint64_t remainder_magnitude;
    if (denominator == 0) return 0;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    remainder_magnitude = remainder < 0 ? (uint64_t)(-remainder) : (uint64_t)remainder;
    if (remainder_magnitude * 2u > denominator_magnitude ||
        (remainder_magnitude * 2u == denominator_magnitude && quotient % 2 != 0)) {
        quotient += negative ? -1 : 1;
    }
    if (quotient < INT32_MIN || quotient > INT32_MAX) return 0;
    *out = (int32_t)quotient;
    return 1;
}

static int oracle_solve(const geomaris_matrix2_q *matrix, int32_t rhs_x, int32_t rhs_y,
                        int32_t *out_x, int32_t *out_y)
{
    int64_t a, b, c, d, det, nx, ny;
    int32_t x, y;
    size_t i;
    if (matrix == NULL || out_x == NULL || out_y == NULL || out_x == out_y ||
        !in_q15(rhs_x) || !in_q15(rhs_y)) return 0;
    for (i = 0u; i < 4u; ++i) if (!in_q15(matrix->element[i])) return 0;
    a = matrix->element[0]; b = matrix->element[1];
    c = matrix->element[2]; d = matrix->element[3];
    det = a * d - b * c;
    if (det == 0) return 0;
    nx = (d * rhs_x - b * rhs_y) * INT64_C(32768);
    ny = (a * rhs_y - c * rhs_x) * INT64_C(32768);
    if (!round_ratio_oracle(nx, det, &x) || !round_ratio_oracle(ny, det, &y)) return 0;
    *out_x = x;
    *out_y = y;
    return 1;
}

int main(void)
{
    geomaris_matrix2_q matrix = {{0, 0, 0, 0}};
    int32_t x = 111, y = 222, expected_x, expected_y;
    const int32_t sentinel_x = 111, sentinel_y = 222;
    uint32_t seed = UINT32_C(0x527501), iteration;
    int32_t a, b, c, d, rx, ry;

    CHECK(!geomaris_matrix2_solve_q(NULL, 0, 0, &x, &y) && x == sentinel_x && y == sentinel_y);
    CHECK(!geomaris_matrix2_solve_q(&matrix, 0, 0, NULL, &y) && x == sentinel_x && y == sentinel_y);
    CHECK(!geomaris_matrix2_solve_q(&matrix, 0, 0, &x, NULL) && x == sentinel_x && y == sentinel_y);
    CHECK(!geomaris_matrix2_solve_q(&matrix, 0, 0, &x, &x) && x == sentinel_x && y == sentinel_y);
    CHECK(!geomaris_matrix2_solve_q(&matrix, 0, 0, &x, &y) && x == sentinel_x && y == sentinel_y);

    matrix = (geomaris_matrix2_q){{32768, 0, 0, 1}};
    CHECK(!geomaris_matrix2_solve_q(&matrix, 0, 0, &x, &y));
    matrix = (geomaris_matrix2_q){{1, 0, 0, 1}};
    CHECK(!geomaris_matrix2_solve_q(&matrix, 32768, 0, &x, &y));
    CHECK(!geomaris_matrix2_solve_q(&matrix, -32769, 0, &x, &y));
    matrix = (geomaris_matrix2_q){{1, 2, 2, 4}};
    CHECK(!geomaris_matrix2_solve_q(&matrix, 1, 2, &x, &y));

    matrix = (geomaris_matrix2_q){{16384, 0, 0, 16384}};
    CHECK(geomaris_matrix2_solve_q(&matrix, 32767, -32768, &x, &y));
    CHECK(x == 65534 && y == -65536);
    matrix = (geomaris_matrix2_q){{32765, 32767, 32762, 32766}};
    CHECK(geomaris_matrix2_solve_q(&matrix, -1, -1, &x, &y));
    CHECK(x == 0 && y == -2);
    CHECK(geomaris_matrix2_solve_q(&matrix, -3, -3, &x, &y));
    CHECK(x == 2 && y == -4);
    matrix = (geomaris_matrix2_q){{32767, 32766, 32766, 32765}};
    x = sentinel_x; y = sentinel_y;
    CHECK(!geomaris_matrix2_solve_q(&matrix, 32767, -32768, &x, &y));
    CHECK(x == sentinel_x && y == sentinel_y);

    for (a = -2; a <= 2; ++a)
        for (b = -2; b <= 2; ++b)
            for (c = -2; c <= 2; ++c)
                for (d = -2; d <= 2; ++d)
                    for (rx = -2; rx <= 2; ++rx)
                        for (ry = -2; ry <= 2; ++ry) {
                            int expected_valid;
                            matrix = (geomaris_matrix2_q){{a, b, c, d}};
                            x = sentinel_x; y = sentinel_y;
                            expected_valid = oracle_solve(&matrix, rx, ry, &expected_x, &expected_y);
                            CHECK(geomaris_matrix2_solve_q(&matrix, rx, ry, &x, &y) == (expected_valid != 0));
                            if (expected_valid) CHECK(x == expected_x && y == expected_y);
                            else CHECK(x == sentinel_x && y == sentinel_y);
                        }

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        int expected_valid;
        matrix.element[0] = as_q15(next_u32(&seed));
        matrix.element[1] = as_q15(next_u32(&seed));
        matrix.element[2] = as_q15(next_u32(&seed));
        matrix.element[3] = as_q15(next_u32(&seed));
        rx = as_q15(next_u32(&seed)); ry = as_q15(next_u32(&seed));
        x = sentinel_x; y = sentinel_y;
        expected_valid = oracle_solve(&matrix, rx, ry, &expected_x, &expected_y);
        CHECK(geomaris_matrix2_solve_q(&matrix, rx, ry, &x, &y) == (expected_valid != 0));
        if (expected_valid) CHECK(x == expected_x && y == expected_y);
        else CHECK(x == sentinel_x && y == sentinel_y);
    }
    return 0;
}
