#ifndef GEOMARIS_GEOMARIS_VECTOR_ANGLE3_Q_H
#define GEOMARIS_GEOMARIS_VECTOR_ANGLE3_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>

/* Unsigned smaller angle between signed Q15 3D vectors, Q0.32 turns [0,1/2]. */
bool geomaris_vector_angle3_q(const int16_t a_q15[3], const int16_t b_q15[3],
                        uint32_t *angle_turns_q0_32);
#ifdef __cplusplus
}
#endif
#endif
