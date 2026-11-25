#include "geomaris_internal/quat_norm2_q.h"

#include <stdint.h>

#define ONE_Q30 INT32_C(1073741824)

int main(void)
{
    uint32_t state = UINT32_C(0x5EED3541);
    unsigned i;
    for (i = 0u; i < 100000u; ++i) {
        int32_t q[4];
        int64_t x, y;
        uint64_t actual = UINT64_MAX;
        uint64_t expected;
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        x = (int64_t)(state % UINT32_C(2147483649)) - ONE_Q30;
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        y = (int64_t)(state % UINT32_C(2147483649)) - ONE_Q30;
        q[0] = (int32_t)x;
        q[1] = (int32_t)y;
        q[2] = 0;
        q[3] = 0;
        expected = (uint64_t)(x * x) + (uint64_t)(y * y);
        if (!geomaris_quat_norm2_q(q, &actual) || actual != expected) return 1;
    }
    return 0;
}
