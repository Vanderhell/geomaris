#include "geomaris/geomaris_point_lex_compare2_i32.h"

int8_t geomaris_point_lex_compare2_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by)
{
    if(ax<bx)return -1;
    if(ax>bx)return 1;
    if(ay<by)return -1;
    if(ay>by)return 1;
    return 0;
}
