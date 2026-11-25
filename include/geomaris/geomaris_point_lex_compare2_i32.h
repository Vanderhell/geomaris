#ifndef GEOMARIS_GEOMARIS_POINT_LEX_COMPARE2_I32_H
#define GEOMARIS_GEOMARIS_POINT_LEX_COMPARE2_I32_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>

/* Compare 2D int32 points in tuple order: x first, then y. Returns -1/0/+1. */
int8_t geomaris_point_lex_compare2_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by);
#ifdef __cplusplus
}
#endif
#endif
