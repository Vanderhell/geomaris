#include <geomaris/geomaris_quat_to_axis_angle_q.h>

#include <stddef.h>
#include <stdint.h>

#define ONE INT32_C(1073741824)
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

int main(void)
{
    int32_t q[4] = { ONE, 0, 0, 0 };
    geomaris_quat_axis_angle_q out = { { 7, 8, 9 }, 10u };
    uint32_t state = UINT32_C(0x1371cafe);
    unsigned i;
    CHECK(!geomaris_quat_to_axis_angle_q(NULL, &out));
    CHECK(!geomaris_quat_to_axis_angle_q(q, NULL));
    q[0] = q[1] = q[2] = q[3] = 0;
    CHECK(!geomaris_quat_to_axis_angle_q(q, &out));
    CHECK(out.axis_q1_30[0] == 7 && out.axis_q1_30[1] == 8 &&
          out.axis_q1_30[2] == 9 && out.angle_turns_q0_32 == 10u);
    q[0] = ONE;
    CHECK(geomaris_quat_to_axis_angle_q(q, &out));
    CHECK(out.axis_q1_30[0] == 0 && out.axis_q1_30[1] == 0 &&
          out.axis_q1_30[2] == 0 && out.angle_turns_q0_32 == 0u);
    q[0] = 0; q[1] = -ONE; q[2] = q[3] = 0;
    CHECK(geomaris_quat_to_axis_angle_q(q, &out));
    CHECK(out.axis_q1_30[0] == ONE && out.axis_q1_30[1] == 0 && out.axis_q1_30[2] == 0);
    CHECK(out.angle_turns_q0_32 == UINT32_C(0x80000000));

    for (i = 0u; i < 10000u; ++i) {
        unsigned j;
        uint64_t axis_norm2 = 0u;
        for (j = 0u; j < 4u; ++j) {
            state = state * UINT32_C(1664525) + UINT32_C(1013904223);
            q[j] = (int32_t)state;
        }
        if ((q[0]|q[1]|q[2]|q[3]) == 0) q[0] = 1;
        CHECK(geomaris_quat_to_axis_angle_q(q, &out));
        CHECK(out.angle_turns_q0_32 <= UINT32_C(0x80000000));
        if (out.angle_turns_q0_32 != 0u) {
            for (j = 0u; j < 3u; ++j) {
                int64_t v = out.axis_q1_30[j];
                axis_norm2 += (uint64_t)(v*v);
            }
            CHECK(axis_norm2 > UINT64_C(1152921504606846976) - (UINT64_C(1) << 36));
            CHECK(axis_norm2 < UINT64_C(1152921504606846976) + (UINT64_C(1) << 36));
        }
    }
    return 0;
}
