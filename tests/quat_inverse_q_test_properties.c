#include <geomaris/geomaris_quat_inverse_q.h>

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

int main(void)
{
    int32_t input[4] = { INT32_C(1073741824), 0, 0, 0 };
    int32_t out[4] = { 7, 8, 9, 10 };
    uint32_t state = UINT32_C(0x1364cafe);
    unsigned i;
    CHECK(!geomaris_quat_inverse_q(NULL, out));
    CHECK(!geomaris_quat_inverse_q(input, NULL));
    CHECK(!geomaris_quat_inverse_q((int32_t[4]){ 0, 0, 0, 0 }, out));
    CHECK(out[0] == 7 && out[1] == 8 && out[2] == 9 && out[3] == 10);
    CHECK(geomaris_quat_inverse_q(input, out));
    CHECK(out[0] == INT32_C(1073741824) && out[1] == 0 && out[2] == 0 && out[3] == 0);

    input[0] = 1;
    out[0] = 7; out[1] = 8; out[2] = 9; out[3] = 10;
    CHECK(!geomaris_quat_inverse_q(input, out));
    CHECK(out[0] == 7 && out[1] == 8 && out[2] == 9 && out[3] == 10);

    input[0] = INT32_MIN; input[1] = INT32_MIN;
    input[2] = INT32_MIN; input[3] = INT32_MIN;
    CHECK(geomaris_quat_inverse_q(input, out));
    CHECK(out[0] == -INT32_C(134217728));
    CHECK(out[1] == INT32_C(134217728) && out[2] == INT32_C(134217728) &&
          out[3] == INT32_C(134217728));

    input[0] = INT32_MAX; input[1] = INT32_MIN; input[2] = 0; input[3] = 0;
    CHECK(geomaris_quat_inverse_q(input, out));
    CHECK(out[0] > 0 && out[1] > 0);
    CHECK(geomaris_quat_inverse_q(input, input));

    for (i = 0u; i < 10000u; ++i) {
        unsigned j;
        for (j = 0u; j < 4u; ++j) {
            state = state * UINT32_C(1664525) + UINT32_C(1013904223);
            input[j] = (int32_t)state;
        }
        if ((input[0] | input[1] | input[2] | input[3]) == 0) input[0] = 1;
        (void)geomaris_quat_inverse_q(input, out);
    }
    return 0;
}
