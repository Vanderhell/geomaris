#ifndef RM_VECTOR_COSINE2_Q_H
#define RM_VECTOR_COSINE2_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Signed Q15 cosine similarity for two nonzero signed-Q15 2D vectors. */
bool pc_vector_cosine2_q(const int16_t a_q15[2], const int16_t b_q15[2],
                         int16_t *cosine_q15);
#endif
