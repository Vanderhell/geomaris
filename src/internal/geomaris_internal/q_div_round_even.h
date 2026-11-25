#ifndef GEOMARIS_INTERNAL_Q_DIV_ROUND_EVEN_H
#define GEOMARIS_INTERNAL_Q_DIV_ROUND_EVEN_H
#include <stdbool.h>
#include <stdint.h>
/* Compute (a*2^f)/b to int32, nearest-even; f=0..31, b must be nonzero. */
bool geomaris_q_div_round_even(int32_t a,int32_t b,unsigned fractional_bits,int32_t *quotient);
#endif
