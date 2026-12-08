#include <geomaris/geomaris_sphere_overlap3_i32.h>
#include <assert.h>
#include <stdint.h>
#if defined(__SIZEOF_INT128__)
__extension__ typedef unsigned __int128 u128;
#else
typedef long double u128;
#endif
static uint32_t state=UINT32_C(0xaabb1912);
static uint32_t rnd(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int32_t sv(void){uint32_t u=rnd();if(u<=(uint32_t)INT32_MAX)return(int32_t)u;return(int32_t)(-(int32_t)(UINT32_MAX-u)-1);}
static u128 sqd(int32_t a,int32_t b){int64_t d=(int64_t)a-b;u128 m=(u128)(d<0?-d:d);return m*m;}
static int oracle(int32_t*a,uint32_t ar,int32_t*b,uint32_t br){u128 d=sqd(a[0],b[0])+sqd(a[1],b[1])+sqd(a[2],b[2]),r=(u128)ar+br;return d<=r*r;}
int main(void){
 for(int32_t ax=-2;ax<=2;++ax)for(int32_t ay=-2;ay<=2;++ay)for(int32_t az=-2;az<=2;++az)
 for(int32_t bx=-2;bx<=2;++bx)for(int32_t by=-2;by<=2;++by)for(int32_t bz=-2;bz<=2;++bz)
 for(uint32_t ar=0;ar<4;++ar)for(uint32_t br=0;br<4;++br){int32_t a[3]={ax,ay,az},b[3]={bx,by,bz};assert(geomaris_sphere_overlap3_i32(ax,ay,az,ar,bx,by,bz,br)==oracle(a,ar,b,br));}
 for(unsigned i=0;i<100000;++i){int32_t a[3],b[3];for(unsigned k=0;k<3;++k){a[k]=sv();b[k]=sv();}uint32_t ar=rnd(),br=rnd();assert(geomaris_sphere_overlap3_i32(a[0],a[1],a[2],ar,b[0],b[1],b[2],br)==oracle(a,ar,b,br));}
 return 0;
}
