#include "geomaris/geomaris_aabb3_union_i32.h"
#include <assert.h>
#include <stdint.h>
static uint32_t state=UINT32_C(0xaabb8190);
static uint32_t next_u32(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int32_t svalue(void){uint32_t u=next_u32();if(u<=(uint32_t)INT32_MAX)return(int32_t)u;return(int32_t)(-(int32_t)(UINT32_MAX-u)-1);}
static int32_t mn(int32_t a,int32_t b){return a<b?a:b;}static int32_t mx(int32_t a,int32_t b){return a>b?a:b;}
int main(void){
 int32_t boxes[216][6],out[6];unsigned n=0;
 for(int32_t x0=-1;x0<=1;++x0)for(int32_t x1=x0;x1<=1;++x1)
 for(int32_t y0=-1;y0<=1;++y0)for(int32_t y1=y0;y1<=1;++y1)
 for(int32_t z0=-1;z0<=1;++z0)for(int32_t z1=z0;z1<=1;++z1){boxes[n][0]=x0;boxes[n][1]=y0;boxes[n][2]=z0;boxes[n][3]=x1;boxes[n][4]=y1;boxes[n][5]=z1;++n;}
 for(unsigned i=0;i<n;++i)for(unsigned j=0;j<n;++j){int32_t*a=boxes[i],*b=boxes[j];assert(geomaris_aabb3_union_i32(a[0],a[1],a[2],a[3],a[4],a[5],b[0],b[1],b[2],b[3],b[4],b[5],out));for(unsigned k=0;k<3;++k)assert(out[k]==mn(a[k],b[k])&&out[k+3]==mx(a[k+3],b[k+3]));}
 for(unsigned i=0;i<100000;++i){int32_t v[12],a[6],b[6];for(unsigned k=0;k<12;++k)v[k]=svalue();for(unsigned k=0;k<3;++k){a[k]=mn(v[k],v[k+3]);a[k+3]=mx(v[k],v[k+3]);b[k]=mn(v[k+6],v[k+9]);b[k+3]=mx(v[k+6],v[k+9]);}assert(geomaris_aabb3_union_i32(a[0],a[1],a[2],a[3],a[4],a[5],b[0],b[1],b[2],b[3],b[4],b[5],out));for(unsigned k=0;k<3;++k)assert(out[k]==mn(a[k],b[k])&&out[k+3]==mx(a[k+3],b[k+3]));}
 out[0]=7;assert(!geomaris_aabb3_union_i32(1,0,0,0,1,1,0,0,0,1,1,1,out));assert(out[0]==7);assert(!geomaris_aabb3_union_i32(0,0,0,1,1,1,0,0,0,1,1,1,0));
 assert(geomaris_aabb3_union_i32(INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX,out));assert(out[0]==INT32_MIN&&out[1]==INT32_MIN&&out[2]==INT32_MIN&&out[3]==INT32_MAX&&out[4]==INT32_MAX&&out[5]==INT32_MAX);return 0;
}
