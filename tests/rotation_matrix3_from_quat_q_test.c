#include "geomaris_internal/geomaris_rotation_matrix3_from_quat_q.h"

#include <stddef.h>
#include <stdint.h>

#define Q30_ONE INT32_C(1073741824)
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static int64_t row_dot(const geomaris_matrix3_q *matrix, unsigned a, unsigned b)
{
    int64_t dot = 0;
    for (unsigned i = 0; i < 3; ++i) {
        dot += (int64_t)matrix->element[3u*a+i] * matrix->element[3u*b+i];
    }
    return dot;
}

int main(void)
{
    int32_t identity[4] = {Q30_ONE, 0, 0, 0};
    int32_t zero[4] = {0, 0, 0, 0};
    geomaris_matrix3_q matrix = {{7, 8, 9, 10, 11, 12, 13, 14, 15}};
    uint32_t seed = 1396;

    CHECK(!geomaris_rotation_matrix3_from_quat_q(NULL, &matrix));
    CHECK(!geomaris_rotation_matrix3_from_quat_q(identity, NULL));
    CHECK(!geomaris_rotation_matrix3_from_quat_q(zero, &matrix));
    CHECK(matrix.element[0] == 7 && matrix.element[8] == 15);

    CHECK(geomaris_rotation_matrix3_from_quat_q(identity, &matrix));
    for (unsigned i = 0; i < 9; ++i) {
        CHECK(matrix.element[i] == ((i % 4u) == 0u ? Q30_ONE : 0));
    }

    int32_t quarter_z[4] = {759250125, 0, 0, 759250125};
    CHECK(geomaris_rotation_matrix3_from_quat_q(quarter_z, &matrix));
    CHECK(matrix.element[0] >= -8 && matrix.element[0] <= 8);
    CHECK(matrix.element[1] >= -Q30_ONE && matrix.element[1] <= -Q30_ONE + 8);
    CHECK(matrix.element[3] >= Q30_ONE - 8 && matrix.element[3] <= Q30_ONE);
    int32_t negated[4] = {-759250125, 0, 0, -759250125};
    geomaris_matrix3_q sign_equivalent;
    CHECK(geomaris_rotation_matrix3_from_quat_q(negated, &sign_equivalent));
    for (unsigned i = 0; i < 9; ++i) CHECK(matrix.element[i] == sign_equivalent.element[i]);

    for (unsigned i = 0; i < 10000; ++i) {
        int32_t q[4];
        for (unsigned j = 0; j < 4; ++j) {
            seed = seed * UINT32_C(1664525) + UINT32_C(1013904223);
            q[j] = (int32_t)seed;
        }
        if ((q[0] | q[1] | q[2] | q[3]) == 0) q[0] = 1;
        CHECK(geomaris_rotation_matrix3_from_quat_q(q, &matrix));
        for (unsigned j = 0; j < 9; ++j) {
            CHECK(matrix.element[j] >= -Q30_ONE && matrix.element[j] <= Q30_ONE);
        }
        for (unsigned row = 0; row < 3; ++row) {
            const int64_t norm = row_dot(&matrix, row, row);
            CHECK(norm >= (INT64_C(1) << 60) - (INT64_C(1) << 37));
            CHECK(norm <= (INT64_C(1) << 60) + (INT64_C(1) << 37));
            for (unsigned other = row + 1; other < 3; ++other) {
                const int64_t dot = row_dot(&matrix, row, other);
                CHECK(dot >= -(INT64_C(1) << 37) && dot <= (INT64_C(1) << 37));
            }
        }
    }
    return 0;
}