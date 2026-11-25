#include "geomaris/geomaris_sphere_contains3_i32.h"
#include <assert.h>
#include <stdint.h>
static uint32_t state=UINT32_C(0xabb11911);
static uint32_t rnd(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int32_t sv(void){uint32_t u=rnd();if(u<=(uint32_t)INT32_MAX)return(int32_t)u;return(int32_t)(-(int32_t)(UINT32_MAX-u)-1);}
static uint64_t sq(int32_t a,int32_t b){int64_t d=(int64_t)a-b;uint64_t m=d<0?(uint64_t)(-d):(uint64_t)d;return m*m;}
static int oracle(int32_t cx,int32_t cy,int32_t cz,uint32_t r,int32_t x,int32_t y,int32_t z){uint64_t a=sq(cx,x),b=sq(cy,y),c=sq(cz,z),lim=(uint64_t)r*r;if(UINT64_MAX-a<b)return 0;a+=b;if(UINT64_MAX-a<c)return 0;a+=c;return a<=lim;}
int main(void){
 for(int32_t cx=-2;cx<=2;++cx)for(int32_t cy=-2;cy<=2;++cy)for(int32_t cz=-2;cz<=2;++cz)
 for(int32_t x=-2;x<=2;++x)for(int32_t y=-2;y<=2;++y)for(int32_t z=-2;z<=2;++z)for(uint32_t r=0;r<=3;++r)
 assert(geomaris_sphere_contains3_i32(cx,cy,cz,r,x,y,z)==oracle(cx,cy,cz,r,x,y,z));
 for(unsigned i=0;i<100000;++i){int32_t c[3],p[3];for(unsigned k=0;k<3;++k){c[k]=sv();p[k]=sv();}uint32_t r=rnd();assert(geomaris_sphere_contains3_i32(c[0],c[1],c[2],r,p[0],p[1],p[2])==oracle(c[0],c[1],c[2],r,p[0],p[1],p[2]));}
 assert(geomaris_sphere_contains3_i32(INT32_MIN,0,0,UINT32_MAX,INT32_MAX,0,0));
 assert(!geomaris_sphere_contains3_i32(INT32_MIN,0,0,UINT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX));
 return 0;
}
