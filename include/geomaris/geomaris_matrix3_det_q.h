#ifndef GEOMARIS_GEOMARIS_MATRIX3_DET_Q_H
#define GEOMARIS_GEOMARIS_MATRIX3_DET_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>

/* Row-major 3x3 Q15 matrix; determinant is returned as exact raw Q45. */
typedef struct { int16_t element[9]; } geomaris_matrix3_q15;

bool geomaris_matrix3_det_q(const geomaris_matrix3_q15 *matrix, int64_t *determinant_q45);
#ifdef __cplusplus
}
#endif
#endif
