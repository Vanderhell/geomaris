#include "geomaris/geomaris_aabb3_distance2_i32.h"
#include <assert.h>
#include <stdint.h>
static uint32_t state=UINT32_C(0xaabb1019);
static uint32_t rnd(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int32_t sv(void){uint32_t u=rnd();if(u<=(uint32_t)INT32_MAX)return(int32_t)u;return(int32_t)(-(int32_t)(UINT32_MAX-u)-1);}
static int32_t mn(int32_t a,int32_t b){return a<b?a:b;}static int32_t mx(int32_t a,int32_t b){return a>b?a:b;}
static uint64_t gp(int32_t a0,int32_t a1,int32_t b0,int32_t b1){if(a1<b0)return(uint64_t)((int64_t)b0-a1);if(b1<a0)return(uint64_t)((int64_t)a0-b1);return 0;}
static int oracle(int32_t*a,int32_t*b,uint64_t*out){uint64_t s=0;for(unsigned i=0;i<3;++i){uint64_t d=gp(a[i],a[i+3],b[i],b[i+3]),q=d*d;if(UINT64_MAX-s<q)return 0;s+=q;}*out=s;return 1;}
int main(void){
 int32_t boxes[216][6];unsigned n=0;
 for(int32_t x0=-1;x0<=1;++x0)for(int32_t x1=x0;x1<=1;++x1)for(int32_t y0=-1;y0<=1;++y0)for(int32_t y1=y0;y1<=1;++y1)for(int32_t z0=-1;z0<=1;++z0)for(int32_t z1=z0;z1<=1;++z1){boxes[n][0]=x0;boxes[n][1]=y0;boxes[n][2]=z0;boxes[n][3]=x1;boxes[n][4]=y1;boxes[n][5]=z1;++n;}
 for(unsigned i=0;i<n;++i)for(unsigned j=0;j<n;++j){uint64_t got=99,exp=0;int ok=oracle(boxes[i],boxes[j],&exp);int32_t*a=boxes[i],*b=boxes[j];int actual=geomaris_aabb3_distance2_i32(a[0],a[1],a[2],a[3],a[4],a[5],b[0],b[1],b[2],b[3],b[4],b[5],&got);assert(actual==ok);if(ok)assert(got==exp);}
 for(unsigned i=0;i<100000;++i){int32_t v[12],a[6],b[6];for(unsigned k=0;k<12;++k)v[k]=sv();for(unsigned k=0;k<3;++k){a[k]=mn(v[k],v[k+3]);a[k+3]=mx(v[k],v[k+3]);b[k]=mn(v[k+6],v[k+9]);b[k+3]=mx(v[k+6],v[k+9]);}uint64_t got=44,exp=0;int ok=oracle(a,b,&exp);int actual=geomaris_aabb3_distance2_i32(a[0],a[1],a[2],a[3],a[4],a[5],b[0],b[1],b[2],b[3],b[4],b[5],&got);assert(actual==ok);if(ok)assert(got==exp);}
 {uint64_t out=77;assert(!geomaris_aabb3_distance2_i32(INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX,&out));assert(out==77);assert(!geomaris_aabb3_distance2_i32(0,0,0,1,1,1,0,0,0,1,1,1,0));}
 return 0;
}
