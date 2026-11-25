#include <geomaris/geomaris_sector_distance_u32.h>
#include <stdint.h>
int main(void) { return geomaris_sector_distance_u32(UINT32_C(0), UINT32_MAX) == UINT32_C(1) ? 0 : 1; }
