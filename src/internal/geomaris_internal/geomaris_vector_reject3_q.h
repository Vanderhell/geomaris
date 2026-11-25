#ifndef GEOMARIS_INTERNAL_GEOMARIS_VECTOR_REJECT3_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_VECTOR_REJECT3_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Remove the component of signed-Q15 int16 a parallel to nonzero b; fail atomically if output does not fit. */
bool geomaris_vector_reject3_q(const int16_t a_q15[3], const int16_t b_q15[3], int16_t out_q15[3]);
#endif
