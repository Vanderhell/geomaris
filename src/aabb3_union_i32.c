#include "geomaris/geomaris_aabb3_union_i32.h"
#include <stddef.h>

bool geomaris_aabb3_union_i32(int32_t a0,int32_t a1,int32_t a2,int32_t a3,int32_t a4,int32_t a5,
                        int32_t b0,int32_t b1,int32_t b2,int32_t b3,int32_t b4,int32_t b5,
                        int32_t out[6])
{
    int32_t r[6];
    if(out==NULL||a0>a3||a1>a4||a2>a5||b0>b3||b1>b4||b2>b5)return false;
    r[0]=a0<b0?a0:b0;r[1]=a1<b1?a1:b1;r[2]=a2<b2?a2:b2;
    r[3]=a3>b3?a3:b3;r[4]=a4>b4?a4:b4;r[5]=a5>b5?a5:b5;
    for(unsigned i=0;i<6;++i)out[i]=r[i];
    return true;
}
