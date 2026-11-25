#ifndef GEOMARIS_GEOMARIS_HEADING_PITCH_FROM_VEC3_Q_H
#define GEOMARIS_GEOMARIS_HEADING_PITCH_FROM_VEC3_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
/* Q1.30 vector -> heading Q0.32 turns CCW from +X and signed pitch turns. */
bool geomaris_heading_pitch_from_vec3_q(const int32_t vector_q1_30[3],
                                  uint32_t *heading_turns_q0_32,
                                  int32_t *pitch_turns_q0_32);
#ifdef __cplusplus
}
#endif
#endif
