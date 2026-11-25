#ifndef GEOMARIS_GEOMARIS_VECTOR_REFLECT3_Q_H
#define GEOMARIS_GEOMARIS_VECTOR_REFLECT3_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>

/* Reflect a signed-Q15 vector across the plane with nonzero normal b; fail atomically if output does not fit. */
bool geomaris_vector_reflect3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);
#ifdef __cplusplus
}
#endif
#endif
