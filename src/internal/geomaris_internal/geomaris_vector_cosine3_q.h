#ifndef GEOMARIS_INTERNAL_GEOMARIS_VECTOR_COSINE3_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_VECTOR_COSINE3_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Signed Q15 cosine similarity for two nonzero signed-Q15 3D vectors. */
bool geomaris_vector_cosine3_q(const int16_t a_q15[3], const int16_t b_q15[3],
                         int16_t *cosine_q15);
#endif
