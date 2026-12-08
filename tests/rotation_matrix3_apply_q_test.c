#include <geomaris/geomaris_rotation_matrix3_apply_q.h>

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define Q30_ONE INT32_C(1073741824)
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    geomaris_matrix3_q identity = {{Q30_ONE, 0, 0, 0, Q30_ONE, 0, 0, 0, Q30_ONE}};
    geomaris_matrix3_q rotation_z = {{0, -Q30_ONE, 0, Q30_ONE, 0, 0, 0, 0, Q30_ONE}};
    int32_t vector[3] = {Q30_ONE, -Q30_ONE, 12345};
    int32_t output[3] = {11, 22, 33};

    CHECK(!geomaris_rotation_matrix3_apply_q(NULL, vector, output));
    CHECK(!geomaris_rotation_matrix3_apply_q(&identity, NULL, output));
    CHECK(!geomaris_rotation_matrix3_apply_q(&identity, vector, NULL));
    CHECK(output[0] == 11 && output[1] == 22 && output[2] == 33);

    CHECK(geomaris_rotation_matrix3_apply_q(&identity, vector, output));
    CHECK(output[0] == vector[0] && output[1] == vector[1] && output[2] == vector[2]);
    CHECK(geomaris_rotation_matrix3_apply_q(&identity, vector, vector));
    CHECK(vector[0] == Q30_ONE && vector[1] == -Q30_ONE && vector[2] == 12345);

    vector[0] = Q30_ONE;
    vector[1] = 0;
    vector[2] = 0;
    CHECK(geomaris_rotation_matrix3_apply_q(&rotation_z, vector, output));
    CHECK(output[0] == 0 && output[1] == Q30_ONE && output[2] == 0);

    geomaris_matrix3_q ties = {{3, 0, 0, 0, 1, 0, 0, 0, 1}};
    vector[0] = INT32_C(1) << 29;
    vector[1] = vector[2] = 0;
    CHECK(geomaris_rotation_matrix3_apply_q(&ties, vector, output));
    CHECK(output[0] == 2); /* 1.5 rounds to the even integer. */

    geomaris_matrix3_q output_overflow = {{INT32_MAX, 0, 0, 0, Q30_ONE, 0, 0, 0, Q30_ONE}};
    vector[0] = INT32_MAX;
    vector[1] = vector[2] = 0;
    output[0] = 11; output[1] = 22; output[2] = 33;
    CHECK(!geomaris_rotation_matrix3_apply_q(&output_overflow, vector, output));
    CHECK(output[0] == 11 && output[1] == 22 && output[2] == 33);

    geomaris_matrix3_q sum_overflow = {{Q30_ONE, 0, 0, 0, Q30_ONE, 0,
                                  INT32_MAX, INT32_MAX, INT32_MAX}};
    vector[0] = vector[1] = vector[2] = INT32_MAX;
    CHECK(!geomaris_rotation_matrix3_apply_q(&sum_overflow, vector, output));
    CHECK(output[0] == 11 && output[1] == 22 && output[2] == 33);
    return 0;
}
