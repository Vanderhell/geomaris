#ifndef RM_MATRIX2_CONDITION_HINT_Q_H
#define RM_MATRIX2_CONDITION_HINT_Q_H
#include <stdbool.h>
#include <stdint.h>
#include "roundmath/matrix2_q.h"

/* Return Q16 round-even(|det(Aq)| / ||Aq||_F^2), where Aq is max-normalized Q15. */
bool pc_matrix2_condition_hint_q(const pc_matrix2_q *matrix, uint16_t *hint_q16);
#endif
