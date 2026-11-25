#ifndef GEOMARIS_GEOMARIS_MATRIX3_TRANSPOSE_Q_H
#define GEOMARIS_GEOMARIS_MATRIX3_TRANSPOSE_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include "geomaris/geomaris_matrix3_det_q.h"

bool geomaris_matrix3_transpose_q(const geomaris_matrix3_q15 *input, geomaris_matrix3_q15 *result);
#ifdef __cplusplus
}
#endif
#endif
