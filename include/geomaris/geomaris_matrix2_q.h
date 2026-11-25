#ifndef GEOMARIS_GEOMARIS_MATRIX2_Q_H
#define GEOMARIS_GEOMARIS_MATRIX2_Q_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* Row-major 2x2 signed Q matrix; all elements share one caller-selected scale. */
typedef struct { int32_t element[4]; } geomaris_matrix2_q;

#ifdef __cplusplus
}
#endif
#endif
