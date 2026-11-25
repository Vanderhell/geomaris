#include "geomaris/geomaris_line_side_i32.h"
#include "geomaris_internal/line_side_i32.h"
#include <stddef.h>

static int difference_sign_magnitude(int32_t a,int32_t b,uint64_t *magnitude)
{
    int64_t difference=(int64_t)b-(int64_t)a;
    if(difference<0){*magnitude=(uint64_t)(-difference);return -1;}
    *magnitude=(uint64_t)difference;
    return difference>0?1:0;
}

static bool line_side_impl(int32_t ax,int32_t ay,int32_t bx,int32_t by,
                            int32_t px,int32_t py,int8_t *side)
{
    uint64_t abx,aby,apx,apy,left_magnitude,right_magnitude;
    int sx,sy,spx,spy,left_sign,right_sign,result;
    if(side==NULL||(ax==bx&&ay==by))return false;
    sx=difference_sign_magnitude(ax,bx,&abx);
    sy=difference_sign_magnitude(ay,by,&aby);
    spx=difference_sign_magnitude(ax,px,&apx);
    spy=difference_sign_magnitude(ay,py,&apy);
    left_sign=sx*spy;right_sign=sy*spx;
    left_magnitude=abx*apy;right_magnitude=aby*apx;
    if(left_sign>right_sign)result=1;
    else if(left_sign<right_sign)result=-1;
    else if(left_sign>0)result=(left_magnitude>right_magnitude)-(left_magnitude<right_magnitude);
    else if(left_sign<0)result=(left_magnitude<right_magnitude)-(left_magnitude>right_magnitude);
    else result=0;
    *side=(int8_t)result;
    return true;
}

bool geomaris_experiment_line_side_i32(int32_t ax, int32_t ay, int32_t bx, int32_t by,
                                 int32_t px, int32_t py, int8_t *side)
{
    return line_side_impl(ax, ay, bx, by, px, py, side);
}

bool geomaris_line_side_i32(int32_t ax, int32_t ay, int32_t bx, int32_t by,
                      int32_t px, int32_t py, int8_t *side)
{
    return line_side_impl(ax, ay, bx, by, px, py, side);
}
