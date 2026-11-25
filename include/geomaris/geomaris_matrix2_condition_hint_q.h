#ifndef GEOMARIS_GEOMARIS_MATRIX2_CONDITION_HINT_Q_H
#define GEOMARIS_GEOMARIS_MATRIX2_CONDITION_HINT_Q_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stdint.h>
#include "geomaris_matrix2_q.h"

/* Return Q16 round-even(|det(Aq)| / ||Aq||_F^2), where Aq is max-normalized Q15. */
bool geomaris_matrix2_condition_hint_q(const geomaris_matrix2_q *matrix, uint16_t *hint_q16);
#ifdef __cplusplus
}
#endif
#endif
