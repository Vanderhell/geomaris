#ifndef GEOMARIS_GEOMARIS_MATRIX2_SOLVE_Q_H
#define GEOMARIS_GEOMARIS_MATRIX2_SOLVE_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
#include "geomaris_matrix2_q.h"

/* Solve a Q15 2x2 system; inputs must be signed 16-bit raw Q15 values. */
bool geomaris_matrix2_solve_q(const geomaris_matrix2_q *matrix,
                        int32_t rhs_x_q15, int32_t rhs_y_q15,
                        int32_t *solution_x_q15, int32_t *solution_y_q15);
#ifdef __cplusplus
}
#endif
#endif
