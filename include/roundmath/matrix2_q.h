#ifndef PC_GEOMETRY_MATRICES_PC_MATRIX2_Q_H
#define PC_GEOMETRY_MATRICES_PC_MATRIX2_Q_H

#include <stdint.h>

/* Row-major 2x2 signed Q matrix; all elements share one caller-selected scale. */
typedef struct { int32_t element[4]; } pc_matrix2_q;

#endif
