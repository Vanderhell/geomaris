#include "geomaris_internal/matrix2_is_singular_q.h"
#include <stddef.h>
#include <stdint.h>

bool geomaris_matrix2_is_singular_q(const geomaris_matrix2_q *matrix, bool *is_singular)
{
    int64_t diagonal_product, off_diagonal_product;
    if (matrix == NULL || is_singular == NULL) return false;
    diagonal_product = (int64_t)matrix->element[0] * matrix->element[3];
    off_diagonal_product = (int64_t)matrix->element[1] * matrix->element[2];
    *is_singular = diagonal_product == off_diagonal_product;
    return true;
}
