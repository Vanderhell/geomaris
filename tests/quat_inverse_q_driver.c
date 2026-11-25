#include "geomaris/geomaris_quat_inverse_q.h"

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    int32_t q[4];
    while (scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32,
                 &q[0], &q[1], &q[2], &q[3]) == 4) {
        int32_t out[4] = { 123, 456, 789, 1011 };
        int ok = geomaris_quat_inverse_q(q, out);
        printf("%d %" PRId32 " %" PRId32 " %" PRId32 " %" PRId32 "\n",
               ok, out[0], out[1], out[2], out[3]);
    }
    return 0;
}
