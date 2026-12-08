#include <geomaris/geomaris_coplanar4_i32.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#if defined(__SIZEOF_INT128__)
__extension__ typedef __int128 int128_t;
static uint32_t st=1947u;static uint32_t rng(void){st^=st<<13;st^=st>>17;st^=st<<5;return st;}
static int32_t si(uint32_t x){int32_t r;memcpy(&r,&x,sizeof r);return r;}
static int ref(int32_t ax,int32_t ay,int32_t az,int32_t bx,int32_t by,int32_t bz,int32_t cx,int32_t cy,int32_t cz,int32_t dx,int32_t dy,int32_t dz){int128_t x1=(int64_t)bx-ax,y1=(int64_t)by-ay,z1=(int64_t)bz-az,x2=(int64_t)cx-ax,y2=(int64_t)cy-ay,z2=(int64_t)cz-az,x3=(int64_t)dx-ax,y3=(int64_t)dy-ay,z3=(int64_t)dz-az;return x1*(y2*z3-z2*y3)-y1*(x2*z3-z2*x3)+z1*(x2*y3-y2*x3)==0;}
int main(void){int32_t p[27][3],i,j,k,l;unsigned long n=0;for(i=0;i<27;++i){p[i][0]=i/9-1;p[i][1]=(i/3)%3-1;p[i][2]=i%3-1;}for(i=0;i<27;++i)for(j=0;j<27;++j)for(k=0;k<27;++k)for(l=0;l<27;++l){int32_t *a=p[i],*b=p[j],*c=p[k],*d=p[l];bool got=geomaris_coplanar4_i32(a[0],a[1],a[2],b[0],b[1],b[2],c[0],c[1],c[2],d[0],d[1],d[2]);assert(got==(bool)ref(a[0],a[1],a[2],b[0],b[1],b[2],c[0],c[1],c[2],d[0],d[1],d[2]));++n;}for(i=0;i<100000;++i){int32_t q[12];for(j=0;j<12;++j)q[j]=si(rng());assert(geomaris_coplanar4_i32(q[0],q[1],q[2],q[3],q[4],q[5],q[6],q[7],q[8],q[9],q[10],q[11])==(bool)ref(q[0],q[1],q[2],q[3],q[4],q[5],q[6],q[7],q[8],q[9],q[10],q[11]));}printf("PASS: %lu exhaustive grid + 100000 seeded full-int32 oracle cases\n",n);return 0;}
#else
int main(void){assert(geomaris_coplanar4_i32(0,0,0,2,0,0,0,3,0,1,1,0));assert(!geomaris_coplanar4_i32(0,0,0,2,0,0,0,3,0,1,1,1));assert(geomaris_coplanar4_i32(1,2,3,1,2,3,4,5,6,-2,-1,0));assert(geomaris_coplanar4_i32(INT32_MIN,0,0,INT32_MAX,0,0,0,INT32_MIN,0,0,INT32_MAX,0));return 0;}
#endif
