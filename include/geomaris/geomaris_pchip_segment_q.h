#ifndef GEOMARIS_GEOMARIS_PCHIP_SEGMENT_Q_H
#define GEOMARIS_GEOMARIS_PCHIP_SEGMENT_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
bool geomaris_pchip_segment_q(int16_t y0, int16_t y1, int16_t y2, int16_t y3,
                        uint32_t t_q0_16, int16_t *out);
#ifdef __cplusplus
}
#endif
#endif
