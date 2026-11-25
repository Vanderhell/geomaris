#include "geomaris/geomaris_vector_project3_q.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
__extension__ typedef __int128 int128_t;
static uint32_t next(uint32_t *s){*s=*s*UINT32_C(1664525)+UINT32_C(1013904223);return *s;}
static int16_t as_i16(uint32_t x){int32_t v=(int32_t)(x&UINT32_C(0xffff));if(v>=32768)v-=65536;return (int16_t)v;}
static uint64_t round_even(uint64_t n,uint64_t d){uint64_t q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return q;}
static int expected(const int16_t a[3],const int16_t b[3],int16_t out[3])
{
    int64_t dot=0;uint64_t den=0;unsigned i;int16_t tmp[3];
    for(i=0;i<3u;++i){dot+=(int64_t)a[i]*b[i];den+=(uint64_t)((int32_t)b[i]*b[i]);}
    if(den==0u)return 0;
    for(i=0;i<3u;++i){int64_t n=(int64_t)b[i]*dot;uint64_t q=round_even((uint64_t)(n<0?-n:n),den);
        if((n<0&&q>32768u)||(n>=0&&q>32767u))return 0;
        tmp[i]=n<0?(q==32768u?INT16_MIN:(int16_t)-(int32_t)q):(int16_t)q;
    }
    for(i=0;i<3u;++i)out[i]=tmp[i];
    return 1;
}
static int check(const int16_t a[3],const int16_t b[3])
{
        int16_t got[3]={111,222,333},ref[3]={0,0,0};int valid=expected(a,b,ref);unsigned i;int64_t dot=0;uint64_t den=0;
    for(i=0;i<3u;++i){dot+=(int64_t)a[i]*b[i];den+=(uint64_t)((int32_t)b[i]*b[i]);}
    int actual=geomaris_vector_project3_q(a,b,got);
    if(actual!=valid)return 0;
    for(i=0;i<3u;++i)if(valid?got[i]!=ref[i]:got[i]!=(int16_t)(i==0u?111:(i==1u?222:333)))return 0;
    if(valid){
        for(i=0;i<3u;++i){int128_t error=(int128_t)got[i]*den-(int128_t)b[i]*dot;if(error<0)error=-error;if(error*2>(int128_t)den)return 0;}
    }
    return 1;
}
int main(void)
{
    static const int16_t edge[]={INT16_MIN,-32767,-1,0,1,32766,INT16_MAX};
    int16_t a[3]={0,0,0},b[3]={0,0,0},out[3]={7,8,9};size_t i,j,k,l,m,r;uint32_t seed=UINT32_C(0x546A05),n;
    CHECK(!geomaris_vector_project3_q(NULL,b,out)&&out[0]==7&&out[1]==8&&out[2]==9);
    CHECK(!geomaris_vector_project3_q(a,NULL,out)&&out[0]==7&&out[1]==8&&out[2]==9);
    CHECK(!geomaris_vector_project3_q(a,b,NULL));
    a[0]=1;a[1]=a[2]=0;b[0]=b[1]=b[2]=0;CHECK(!geomaris_vector_project3_q(a,b,out)&&out[0]==7);
    for(i=0;i<7u;++i)for(j=0;j<7u;++j)for(k=0;k<7u;++k)for(l=0;l<7u;++l)for(m=0;m<7u;++m)for(r=0;r<7u;++r){a[0]=edge[i];a[1]=edge[j];a[2]=edge[k];b[0]=edge[l];b[1]=edge[m];b[2]=edge[r];CHECK(check(a,b));}
    for(i=0;i<1331u;++i)for(j=0;j<1331u;++j){a[0]=(int16_t)((int32_t)(i/121u)-5);a[1]=(int16_t)((int32_t)((i/11u)%11u)-5);a[2]=(int16_t)((int32_t)(i%11u)-5);b[0]=(int16_t)((int32_t)(j/121u)-5);b[1]=(int16_t)((int32_t)((j/11u)%11u)-5);b[2]=(int16_t)((int32_t)(j%11u)-5);CHECK(check(a,b));}
    for(n=0;n<500000u;++n){for(i=0;i<3u;++i){a[i]=as_i16(next(&seed));b[i]=as_i16(next(&seed));}CHECK(check(a,b));}
    a[0]=32767;a[1]=32767;a[2]=0;b[0]=3;b[1]=1;b[2]=0;CHECK(!geomaris_vector_project3_q(a,b,out));
    a[0]=0;a[1]=0;a[2]=0;b[0]=1;b[1]=2;b[2]=3;CHECK(geomaris_vector_project3_q(a,b,out)&&out[0]==0&&out[1]==0&&out[2]==0);
    a[0]=11;a[1]=-22;a[2]=33;b[0]=a[0];b[1]=a[1];b[2]=a[2];CHECK(geomaris_vector_project3_q(a,b,out)&&out[0]==a[0]&&out[1]==a[1]&&out[2]==a[2]);
    a[0]=3;a[1]=4;a[2]=5;b[0]=1;b[1]=2;b[2]=3;CHECK(geomaris_vector_project3_q(a,b,b));
    puts("endpoint, exhaustive reduced, seeded exact-rational differential and alias tests PASS");return 0;
}
