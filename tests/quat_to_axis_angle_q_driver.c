#include <geomaris/geomaris_quat_to_axis_angle_q.h>

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    int32_t q[4];
    while (scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32,
                 &q[0], &q[1], &q[2], &q[3]) == 4) {
        geomaris_quat_axis_angle_q result = { { 123, 456, 789 }, UINT32_C(0xabcdef01) };
        int ok = geomaris_quat_to_axis_angle_q(q, &result);
        printf("%d %" PRId32 " %" PRId32 " %" PRId32 " %" PRIu32 "\n",
               ok, result.axis_q1_30[0], result.axis_q1_30[1],
               result.axis_q1_30[2], result.angle_turns_q0_32);
    }
    return 0;
}
