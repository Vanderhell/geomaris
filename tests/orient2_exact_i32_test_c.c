#include <geomaris/geomaris_orient2_exact_i32.h>
#include <assert.h>
#include <stdint.h>

typedef struct { int32_t x,y; } point;
static int oracle_small(point a,point b,point c) {
    int64_t d=((int64_t)b.x-(int64_t)a.x)*((int64_t)c.y-(int64_t)a.y)-((int64_t)b.y-(int64_t)a.y)*((int64_t)c.x-(int64_t)a.x);
    return (d>0)-(d<0);
}
static uint32_t next(uint32_t*s){*s^=*s<<13;*s^=*s>>17;*s^=*s<<5;return *s;}
static int32_t si(uint32_t u){int64_t v=u<=INT32_MAX?(int64_t)u:(int64_t)u-INT64_C(4294967296);return(int32_t)v;}
int main(void){point p[25];int32_t q=-2;unsigned n=0u,i,j,k;uint32_t seed=UINT32_C(0x1941cafe),t;
 for(q=-2;q<=2;++q){int32_t r;for(r=-2;r<=2;++r)p[n++]=(point){q,r};}
 for(i=0;i<25u;++i)for(j=0;j<25u;++j)for(k=0;k<25u;++k){int8_t got=geomaris_orient2_exact_i32(p[i].x,p[i].y,p[j].x,p[j].y,p[k].x,p[k].y);assert(got==oracle_small(p[i],p[j],p[k]));assert(got>=-1&&got<=1);}
 for(t=0u;t<100000u;++t){int32_t ax=si(next(&seed)),ay=si(next(&seed)),bx=si(next(&seed)),by=si(next(&seed)),cx=si(next(&seed)),cy=si(next(&seed));int8_t s=geomaris_orient2_exact_i32(ax,ay,bx,by,cx,cy);int8_t cyclic=geomaris_orient2_exact_i32(bx,by,cx,cy,ax,ay);assert(s>=-1&&s<=1&&s==cyclic);}
 assert(geomaris_orient2_exact_i32(INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX,INT32_MIN,INT32_MAX)==1);
 assert(geomaris_orient2_exact_i32(INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX,INT32_MAX,INT32_MIN)==-1);
 assert(geomaris_orient2_exact_i32(4,-7,4,-7,INT32_MAX,INT32_MIN)==0);
 return 0;}
