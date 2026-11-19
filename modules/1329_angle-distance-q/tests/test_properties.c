#include "../include/pc_angle_distance_q.h"
#include "../../1324_rm_angle_sub_wrap_q/implementation/pc_angle_sub_wrap_q.h"

#include <limits.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static uint32_t reference(int32_t a, int32_t b)
{
    int64_t d = (int64_t)a - (int64_t)b;
    int64_t r = d % INT64_C(411775);
    uint64_t forward;
    if (r < 0) r += INT64_C(411775);
    forward = (uint64_t)r;
    return (uint32_t)(forward <= UINT64_C(205887) ? forward : UINT64_C(411775) - forward);
}

int main(void)
{
    static const int32_t edge[] = {
        INT32_MIN, INT32_MIN + 1, -823550, -411776, -411775,
        -205888, -205887, -1, 0, 1, 205887, 205888,
        411774, 411775, 411776, 823550, INT32_MAX - 1, INT32_MAX
    };
    uint32_t out = UINT32_C(0xdeadbeef);
    CHECK(!pc_angle_distance_q(0, 0, 0));
    CHECK(out == UINT32_C(0xdeadbeef));
    for (unsigned i = 0; i < sizeof edge / sizeof edge[0]; ++i) {
        for (unsigned j = 0; j < sizeof edge / sizeof edge[0]; ++j) {
            int32_t signed_difference;
            CHECK(pc_angle_distance_q(edge[i], edge[j], &out));
            CHECK(out == reference(edge[i], edge[j]));
            CHECK(out <= UINT32_C(205887));
            CHECK(pc_angle_distance_q(edge[j], edge[i], &out));
            CHECK(out == reference(edge[i], edge[j]));
            CHECK(pc_angle_sub_wrap_q(edge[i], edge[j], &signed_difference));
            CHECK(pc_angle_distance_q(edge[i], edge[j], &out));
            CHECK(out == (uint32_t)(signed_difference < 0 ? -signed_difference : signed_difference));
        }
    }
    for (int32_t a = -128; a <= 127; ++a) {
        for (int32_t b = -128; b <= 127; ++b) {
            uint32_t ab, ba, shifted;
            CHECK(pc_angle_distance_q(a, b, &ab));
            CHECK(pc_angle_distance_q(b, a, &ba));
            CHECK(ab == ba && ab == reference(a, b));
            CHECK(pc_angle_distance_q(a + 411775, b - 411775, &shifted));
            CHECK(shifted == ab);
            CHECK(pc_angle_distance_q(a, a, &shifted) && shifted == 0);
        }
    }
    for (uint32_t d = 0; d < UINT32_C(411775); ++d) {
        uint32_t expected = d <= UINT32_C(205887) ? d : UINT32_C(411775) - d;
        CHECK(pc_angle_distance_q((int32_t)d, 0, &out));
        CHECK(out == expected);
    }
    return 0;
}
