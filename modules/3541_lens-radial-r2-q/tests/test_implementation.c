#include "../include/pc_lens_radial_r2_q.h"
#include "roundmath/quat_norm2_q.h"

#include <stdint.h>

#define ONE_Q30 INT32_C(1073741824)
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

int main(void)
{
    uint32_t state = UINT32_C(0x5EED3541);
    uint64_t actual = UINT64_C(0x12345678);
    unsigned i;
    int32_t q[4] = {0, 0, 0, 0};
    CHECK(!pc_lens_radial_r2_q(0, 0, 0));
    CHECK(!pc_lens_radial_r2_q(ONE_Q30 + 1, 0, &actual));
    CHECK(actual == UINT64_C(0x12345678));
    CHECK(!pc_lens_radial_r2_q(0, -ONE_Q30 - 1, &actual));
    CHECK(actual == UINT64_C(0x12345678));
    CHECK(pc_lens_radial_r2_q(-ONE_Q30, ONE_Q30, &actual));
    CHECK(actual == UINT64_C(2305843009213693952));
    CHECK(pc_lens_radial_r2_q(0, 0, &actual) && actual == 0u);
    for (i = 0u; i < 100000u; ++i) {
        int32_t x, y;
        int64_t wide_x, wide_y;
        uint64_t expected, composed = UINT64_MAX;
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        x = (int32_t)((int64_t)(state % UINT32_C(2147483649)) - ONE_Q30);
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        y = (int32_t)((int64_t)(state % UINT32_C(2147483649)) - ONE_Q30);
        wide_x = x;
        wide_y = y;
        expected = (uint64_t)(wide_x * wide_x) + (uint64_t)(wide_y * wide_y);
        CHECK(pc_lens_radial_r2_q(x, y, &actual) && actual == expected);
        q[0] = x; q[1] = y;
        CHECK(pc_quat_norm2_q(q, &composed) && composed == actual);
    }
    return 0;
}
