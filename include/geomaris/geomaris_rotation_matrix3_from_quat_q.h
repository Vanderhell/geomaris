#ifndef GEOMARIS_GEOMARIS_ROTATION_MATRIX3_FROM_QUAT_Q_H
#define GEOMARIS_GEOMARIS_ROTATION_MATRIX3_FROM_QUAT_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include "geomaris_matrix3_q.h"

#include <stdbool.h>
#include <stdint.h>

/* Normalize a nonzero scalar-first Q1.30 quaternion and produce its active
 * row-major Q1.30 rotation matrix. Failure preserves output. */
bool geomaris_rotation_matrix3_from_quat_q(const int32_t quaternion_q1_30[4],
                                     geomaris_matrix3_q *output_q1_30);

#ifdef __cplusplus
}
#endif
#endif