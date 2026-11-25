#ifndef GEOMARIS_GEOMARIS_BARYCENTRIC_INTERP_TRIANGLE_Q_H
#define GEOMARIS_GEOMARIS_BARYCENTRIC_INTERP_TRIANGLE_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
bool geomaris_barycentric_interp_triangle_q(
    int16_t ax, int16_t ay, int16_t value_a_q15,
    int16_t bx, int16_t by, int16_t value_b_q15,
    int16_t cx, int16_t cy, int16_t value_c_q15,
    int16_t px, int16_t py, int16_t *value_q15);
#ifdef __cplusplus
}
#endif
#endif
