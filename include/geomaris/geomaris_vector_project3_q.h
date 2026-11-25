#ifndef GEOMARIS_GEOMARIS_VECTOR_PROJECT3_Q_H
#define GEOMARIS_GEOMARIS_VECTOR_PROJECT3_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>

/* Project signed-Q15 int16 vector a onto nonzero vector b; fail atomically if output does not fit. */
bool geomaris_vector_project3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);
#ifdef __cplusplus
}
#endif
#endif
