#ifndef RM_MATRIX3_VECTOR_Q_H
#define RM_MATRIX3_VECTOR_Q_H
#include <stdbool.h>
#include <stdint.h>
#include "pc_matrix3_det_q.h"

/* Multiply a Q15 3x3 matrix by a Q15 vector; output is widened Q15 int32. */
bool pc_matrix3_vector_q(const pc_matrix3_q15 *matrix,
                         const int16_t vector_q15[3],
                         int32_t result_q15[3]);
#endif
