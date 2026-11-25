#include "geomaris/geomaris_angle_distance_q.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    int32_t a, b;
    while (scanf("%" SCNd32 " %" SCNd32, &a, &b) == 2) {
        uint32_t out;
        if (!geomaris_angle_distance_q(a, b, &out)) return 2;
        printf("%" PRIu32 "\n", out);
    }
    return ferror(stdin) || ferror(stdout) ? 3 : 0;
}
