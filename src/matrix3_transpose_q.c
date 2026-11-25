#include "geomaris/geomaris_matrix3_transpose_q.h"
#include <stddef.h>

bool geomaris_matrix3_transpose_q(const geomaris_matrix3_q15 *input, geomaris_matrix3_q15 *result)
{
    geomaris_matrix3_q15 temporary;
    size_t row, column;
    if (input == NULL || result == NULL) return false;
    for (row = 0u; row < 3u; ++row)
        for (column = 0u; column < 3u; ++column)
            temporary.element[row * 3u + column] = input->element[column * 3u + row];
    *result = temporary;
    return true;
}
