#include "geomaris/geomaris_pchip_segment_q.h"
#include <stddef.h>
static int64_t div_even(int64_t n,int64_t d){if(d<0){n=-n;d=-d;}int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
static int64_t tangent(int64_t a,int64_t b){if(a==0||b==0||((a<0)!=(b<0)))return 0;return div_even(2*a*b,a+b);}
bool geomaris_pchip_segment_q(int16_t a,int16_t b,int16_t c,int16_t d,uint32_t t,int16_t*out){
 int64_t d0=(int64_t)b-a,d1=(int64_t)c-b,d2=(int64_t)d-c,m1,m2,coef2,coef3,v;
 if(out==NULL||t>65536u)return false;
 m1=tangent(d0,d1);m2=tangent(d1,d2);coef2=3*d1-2*m1-m2;coef3=-2*d1+m1+m2;
 v=coef3*65536;
 v=div_even(v*(int64_t)t,65536)+coef2*65536;
 v=div_even(v*(int64_t)t,65536)+m1*65536;
 v=div_even(v*(int64_t)t,65536)+(int64_t)b*65536;
 *out=(int16_t)div_even(v,65536);return true;
}
