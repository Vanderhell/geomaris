#include "geomaris/geomaris_aabb3_distance2_i32.h"
#include <stddef.h>
#include <stdint.h>
static uint64_t gap(int32_t a0,int32_t a1,int32_t b0,int32_t b1)
{
    if(a1<b0)return(uint64_t)((int64_t)b0-(int64_t)a1);
    if(b1<a0)return(uint64_t)((int64_t)a0-(int64_t)b1);
    return 0u;
}
bool geomaris_aabb3_distance2_i32(int32_t ax0,int32_t ay0,int32_t az0,int32_t ax1,int32_t ay1,int32_t az1,
                            int32_t bx0,int32_t by0,int32_t bz0,int32_t bx1,int32_t by1,int32_t bz1,
                            uint64_t *out)
{
    uint64_t d[3],q[3],sum=0;
    if(out==NULL||ax0>ax1||ay0>ay1||az0>az1||bx0>bx1||by0>by1||bz0>bz1)return false;
    d[0]=gap(ax0,ax1,bx0,bx1);d[1]=gap(ay0,ay1,by0,by1);d[2]=gap(az0,az1,bz0,bz1);
    for(unsigned i=0;i<3;++i){q[i]=d[i]*d[i];if(UINT64_MAX-sum<q[i])return false;sum+=q[i];}
    *out=sum;return true;
}
