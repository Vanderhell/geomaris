#include <geomaris/geomaris_sector_distance_u32.h>
#include <stdint.h>

int main(void)
{
    const uint32_t distance = geomaris_sector_distance_u32(UINT32_C(0), UINT32_MAX);
    return distance == UINT32_C(1) ? 0 : 1;
}
