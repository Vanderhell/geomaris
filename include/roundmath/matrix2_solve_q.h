#ifndef RM_MATRIX2_SOLVE_Q_H
#define RM_MATRIX2_SOLVE_Q_H
#include <stdbool.h>
#include <stdint.h>
#include "roundmath/matrix2_q.h"

/* Solve a Q15 2x2 system; inputs must be signed 16-bit raw Q15 values. */
bool pc_matrix2_solve_q(const pc_matrix2_q *matrix,
                        int32_t rhs_x_q15, int32_t rhs_y_q15,
                        int32_t *solution_x_q15, int32_t *solution_y_q15);
#endif
