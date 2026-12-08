#include <geomaris/geomaris_area2_signed_i32.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#if defined(__SIZEOF_INT128__)
__extension__ typedef __int128 int128_t;
static int32_t pts[25][2];
static uint32_t st=1951u;static uint32_t rng(void){st^=st<<13;st^=st>>17;st^=st<<5;return st;}
static int32_t si(uint32_t x){int32_t r;memcpy(&r,&x,sizeof r);return r;}
static int128_t ref(int32_t ax,int32_t ay,int32_t bx,int32_t by,int32_t cx,int32_t cy){return (int128_t)((int64_t)bx-ax)*((int64_t)cy-ay)-(int128_t)((int64_t)by-ay)*((int64_t)cx-ax);}
static void check(int32_t ax,int32_t ay,int32_t bx,int32_t by,int32_t cx,int32_t cy){geomaris_signed_area2_i32 r={9,99};int128_t v=ref(ax,ay,bx,by,cx,cy);uint64_t m=(uint64_t)(v<0?-v:v);assert(geomaris_area2_signed_i32(ax,ay,bx,by,cx,cy,&r));assert(r.sign==(v>0?1:v<0?-1:0)&&r.magnitude==m);}
int main(void){int i,j,k;unsigned t;geomaris_signed_area2_i32 out={7,8};assert(!geomaris_area2_signed_i32(0,0,1,0,0,1,NULL));assert(out.sign==7&&out.magnitude==8);for(i=0;i<25;i++){pts[i][0]=i/5-2;pts[i][1]=i%5-2;}for(i=0;i<25;i++)for(j=0;j<25;j++)for(k=0;k<25;k++)check(pts[i][0],pts[i][1],pts[j][0],pts[j][1],pts[k][0],pts[k][1]);for(t=0;t<100000;t++)check(si(rng()),si(rng()),si(rng()),si(rng()),si(rng()),si(rng()));check(INT32_MIN,INT32_MIN,INT32_MAX,INT32_MIN,INT32_MIN,INT32_MAX);check(INT32_MIN,INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX,INT32_MIN);puts("PASS: 15625 exhaustive triples + 100000 seeded full-int32 cases");return 0;}
#else
int main(void){geomaris_signed_area2_i32 a={7,8};assert(geomaris_area2_signed_i32(0,0,3,0,0,4,&a)&&a.sign==1&&a.magnitude==12u);assert(geomaris_area2_signed_i32(0,0,0,4,3,0,&a)&&a.sign==-1&&a.magnitude==12u);assert(geomaris_area2_signed_i32(1,1,2,2,3,3,&a)&&a.sign==0&&a.magnitude==0u);assert(!geomaris_area2_signed_i32(0,0,1,0,0,1,NULL));return 0;}
#endif
