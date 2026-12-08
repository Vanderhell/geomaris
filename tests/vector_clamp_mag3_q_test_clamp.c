#include <stddef.h>
#include <geomaris/geomaris_vector_clamp_mag3_q.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
static uint32_t next(uint32_t *s){*s=*s*UINT32_C(1664525)+UINT32_C(1013904223);return *s;}
static int16_t as_i16(uint32_t x){int32_t v=(int32_t)(x&UINT32_C(0xffff));if(v>=32768)v-=65536;return (int16_t)v;}
static int check(const int16_t v[3],int16_t cap)
{
    int16_t out[3]={123,456,789},ref[3];uint64_t norm2=0;long double radius,den,ideal_scale;unsigned i;
    for(i=0;i<3u;++i)norm2+=(uint64_t)((int32_t)v[i]*v[i]);
    radius=sqrtl((long double)norm2);den=ceill(radius);
    if(norm2<=(uint64_t)(uint16_t)cap*(uint16_t)cap){for(i=0;i<3u;++i)ref[i]=v[i];ideal_scale=1.0L;}
    else{for(i=0;i<3u;++i){uint32_t mag=v[i]<0?(uint32_t)-(int32_t)v[i]:(uint32_t)v[i];uint32_t q=(uint32_t)((uint64_t)mag*(uint16_t)cap/(uint64_t)den);ref[i]=v[i]<0?(int16_t)-(int32_t)q:(int16_t)q;}ideal_scale=(long double)cap/radius;}
    if(!geomaris_vector_clamp_mag3_q(v,cap,out))return 0;
    for(i=0;i<3u;++i)if(out[i]!=ref[i])return 0;
    {uint64_t out2=0;for(i=0;i<3u;++i)out2+=(uint64_t)((int32_t)out[i]*out[i]);if(out2>(uint64_t)(uint16_t)cap*(uint16_t)cap)return 0;}
    if(ideal_scale!=1.0L){long double e2=0;for(i=0;i<3u;++i){long double d=(long double)out[i]-(long double)v[i]*ideal_scale;e2+=d*d;}if(sqrtl(e2)>3.0L)return 0;}
    return 1;
}
int main(void)
{
    static const int16_t edge[]={INT16_MIN,-1,0,1,INT16_MAX};
    int16_t v[3]={9,8,7},out[3]={2,3,4};size_t i,j,c;uint32_t seed=UINT32_C(0x550A05),n;
    CHECK(!geomaris_vector_clamp_mag3_q(NULL,1,out)&&out[0]==2&&out[1]==3&&out[2]==4);CHECK(!geomaris_vector_clamp_mag3_q(v,-1,out)&&out[0]==2);
    CHECK(!geomaris_vector_clamp_mag3_q(v,1,NULL));CHECK(geomaris_vector_clamp_mag3_q(v,20,out)&&out[0]==9&&out[1]==8&&out[2]==7);
    CHECK(geomaris_vector_clamp_mag3_q(v,0,out)&&out[0]==0&&out[1]==0&&out[2]==0);
    for(i=0;i<125u;++i){v[0]=edge[i/25u];v[1]=edge[(i/5u)%5u];v[2]=edge[i%5u];CHECK(check(v,0));CHECK(check(v,1));CHECK(check(v,INT16_MAX));}
    for(i=0;i<4913u;++i)for(c=0;c<=8u;++c){v[0]=(int16_t)((int32_t)(i/289u)-8);v[1]=(int16_t)((int32_t)((i/17u)%17u)-8);v[2]=(int16_t)((int32_t)(i%17u)-8);CHECK(check(v,(int16_t)c));}
    for(i=0;i<3u;++i)for(j=0;
#ifdef GEOMARIS_EMBEDDED_TEST
        j<8192u;
#else
        j<65536u;
#endif
        ++j){int16_t value=(int16_t)(int32_t)((int32_t)j-32768);v[0]=10000;v[1]=-12000;v[2]=8000;v[i]=value;CHECK(check(v,(int16_t)(j%32768u)));}
    for(n=0u;
#ifdef GEOMARIS_EMBEDDED_TEST
        n<100000u;
#else
        n<500000u;
#endif
        ++n){for(i=0;i<3u;++i)v[i]=as_i16(next(&seed));CHECK(check(v,(int16_t)(next(&seed)&UINT32_C(0x7fff))));}
    puts("endpoint vectors, exhaustive reduced caps, full-component sweeps and seeded radius properties PASS");return 0;
}
