#ifndef RM_QUAT_INVERSE_Q_H
#define RM_QUAT_INVERSE_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Compute the general scalar-first Q1.30 inverse; reject zero/unrepresentable. */
bool pc_quat_inverse_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);

#endif
