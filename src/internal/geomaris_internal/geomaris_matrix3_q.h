#ifndef GEOMARIS_INTERNAL_GEOMARIS_MATRIX3_Q_H
#define GEOMARIS_INTERNAL_GEOMARIS_MATRIX3_Q_H
#include <stdint.h>

/* Row-major 3x3 signed Q1.30 matrix. */
typedef struct {
    int32_t element[9];
} geomaris_matrix3_q;

#endif