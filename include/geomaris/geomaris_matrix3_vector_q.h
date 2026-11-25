#ifndef GEOMARIS_GEOMARIS_MATRIX3_VECTOR_Q_H
#define GEOMARIS_GEOMARIS_MATRIX3_VECTOR_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
#include "geomaris/geomaris_matrix3_det_q.h"

/* Multiply a Q15 3x3 matrix by a Q15 vector; output is widened Q15 int32. */
bool geomaris_matrix3_vector_q(const geomaris_matrix3_q15 *matrix,
                         const int16_t vector_q15[3],
                         int32_t result_q15[3]);
#ifdef __cplusplus
}
#endif
#endif
