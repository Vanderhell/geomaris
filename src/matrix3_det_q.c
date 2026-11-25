#include "geomaris/geomaris_matrix3_det_q.h"
#include <stddef.h>

bool geomaris_matrix3_det_q(const geomaris_matrix3_q15 *matrix, int64_t *determinant_q45)
{
    int64_t minor0, minor1, minor2, determinant;
    if (matrix == NULL || determinant_q45 == NULL) return false;
    minor0 = (int64_t)matrix->element[4] * matrix->element[8] -
             (int64_t)matrix->element[5] * matrix->element[7];
    minor1 = (int64_t)matrix->element[3] * matrix->element[8] -
             (int64_t)matrix->element[5] * matrix->element[6];
    minor2 = (int64_t)matrix->element[3] * matrix->element[7] -
             (int64_t)matrix->element[4] * matrix->element[6];
    determinant = (int64_t)matrix->element[0] * minor0 -
                  (int64_t)matrix->element[1] * minor1 +
                  (int64_t)matrix->element[2] * minor2;
    *determinant_q45 = determinant;
    return true;
}
