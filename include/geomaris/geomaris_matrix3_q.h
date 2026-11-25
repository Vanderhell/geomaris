#ifndef GEOMARIS_GEOMARIS_MATRIX3_Q_H
#define GEOMARIS_GEOMARIS_MATRIX3_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* Row-major 3x3 signed Q1.30 matrix. */
typedef struct {
    int32_t element[9];
} geomaris_matrix3_q;

#ifdef __cplusplus
}
#endif
#endif