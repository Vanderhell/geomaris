#ifndef GEOMARIS_GEOMARIS_VECTOR_ANGLE2_Q_H
#define GEOMARIS_GEOMARIS_VECTOR_ANGLE2_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>

/* Unsigned angle from a to b, as Q0.32 turns in [0, 1/2]. */
bool geomaris_vector_angle2_q(const int16_t a_q15[2], const int16_t b_q15[2],
                        uint32_t *angle_turns_q0_32);
#ifdef __cplusplus
}
#endif
#endif
