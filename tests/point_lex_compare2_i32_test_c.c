#include "geomaris/geomaris_point_lex_compare2_i32.h"
#include <assert.h>
#include <stdint.h>
typedef struct{int32_t x,y;}point;
static int8_t ref(point a,point b){if(a.x<b.x)return -1;if(a.x>b.x)return 1;if(a.y<b.y)return -1;if(a.y>b.y)return 1;return 0;}
static uint32_t next(uint32_t*s){*s^=*s<<13;*s^=*s>>17;*s^=*s<<5;return *s;}
static int32_t si(uint32_t u){int64_t v=u<=INT32_MAX?(int64_t)u:(int64_t)u-INT64_C(4294967296);return(int32_t)v;}
int main(void){point p[25];int32_t x,y;unsigned n=0u,i,j,k,t;uint32_t seed=UINT32_C(0x1944cafe);
 for(x=-2;x<=2;++x)for(y=-2;y<=2;++y)p[n++]=(point){x,y};
 for(i=0;i<25u;++i)for(j=0;j<25u;++j){int8_t c=geomaris_point_lex_compare2_i32(p[i].x,p[i].y,p[j].x,p[j].y);assert(c==ref(p[i],p[j]));assert(c==-geomaris_point_lex_compare2_i32(p[j].x,p[j].y,p[i].x,p[i].y));}
 for(i=0;i<25u;++i)for(j=0;j<25u;++j)for(k=0;k<25u;++k)if(ref(p[i],p[j])<=0&&ref(p[j],p[k])<=0)assert(geomaris_point_lex_compare2_i32(p[i].x,p[i].y,p[k].x,p[k].y)<=0);
 for(t=0u;t<100000u;++t){int32_t ax=si(next(&seed)),ay=si(next(&seed)),bx=si(next(&seed)),by=si(next(&seed));assert(geomaris_point_lex_compare2_i32(ax,ay,bx,by)==ref((point){ax,ay},(point){bx,by}));}
 assert(geomaris_point_lex_compare2_i32(INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX)==-1);
 assert(geomaris_point_lex_compare2_i32(INT32_MAX,INT32_MIN,INT32_MAX,INT32_MAX)==-1);
 return 0;}
