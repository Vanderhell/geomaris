#include "geomaris/geomaris_vector_lerp_norm2_q.h"
#include <stddef.h>
#include <stdint.h>

static uint64_t isqrt_u64(uint64_t n) { uint64_t r=0, bit=UINT64_C(1)<<62; while(bit>n) bit>>=2; while(bit){if(n>=r+bit){n-=r+bit;r=(r>>1)+bit;}else r>>=1;bit>>=2;}return r;}
static int64_t div_even(int64_t n, uint64_t d) { uint64_t m=n<0?(uint64_t)(-n):(uint64_t)n,q=m/d,r=m%d; if(r>d-r || (r==d-r && (q&1u)))++q; return n<0?-(int64_t)q:(int64_t)q;}
bool geomaris_vector_lerp_norm2_q(const int16_t a[2],const int16_t b[2],uint32_t t,int16_t out[2]) {
 int64_t x,y,qx,qy; uint64_t n2,n; int16_t tmp[2]; unsigned i;
 if(!a||!b||!out||t>65536u)return false;
 x=(int64_t)a[0]*(65536u-t)+(int64_t)b[0]*t; y=(int64_t)a[1]*(65536u-t)+(int64_t)b[1]*t;
 qx=div_even(x,65536u); qy=div_even(y,65536u); n2=(uint64_t)(qx*qx)+(uint64_t)(qy*qy); if(n2<UINT64_C(67108864))return false; n=isqrt_u64(n2); if(n2-n*n>n)++n; /* nearest integer norm */
 for(i=0;i<2;i++){int64_t v=div_even((i?qy:qx)*32767,n); if(v>32767)v=32767; if(v< -32767)v=-32767; tmp[i]=(int16_t)v;}
 out[0]=tmp[0];out[1]=tmp[1];return true;
}
