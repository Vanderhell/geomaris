#include <geomaris/geomaris_vector_cosine2_q.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
static uint32_t next(uint32_t *s) { *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }
static int16_t as_i16(uint32_t x) { int32_t v=(int32_t)(x&UINT32_C(0xffff)); if(v>=32768) v-=65536; return (int16_t)v; }
static int16_t oracle(const int16_t a[2],const int16_t b[2])
{
    int64_t dot=(int64_t)a[0]*b[0]+(int64_t)a[1]*b[1];
    uint64_t na=(uint64_t)((int32_t)a[0]*a[0])+(uint64_t)((int32_t)a[1]*a[1]);
    uint64_t nb=(uint64_t)((int32_t)b[0]*b[0])+(uint64_t)((int32_t)b[1]*b[1]);
    double raw=(double)dot*32768.0/sqrt((double)na*(double)nb),mag=fabs(raw),base=floor(mag);
    uint64_t q=(uint64_t)base; double rem=mag-base;
    if(rem>0.5||(rem==0.5&&(q&1u)))++q;
    if(dot<0)return q>=32768u?INT16_MIN:(int16_t)-(int32_t)q;
    return q>=32767u?INT16_MAX:(int16_t)q;
}
static int check(const int16_t a[2],const int16_t b[2],uint32_t *max_error)
{
    int16_t actual; int32_t delta;
    if(!geomaris_vector_cosine2_q(a,b,&actual))return 0;
    delta=(int32_t)actual-oracle(a,b); if(delta<0)delta=-delta;
    if((uint32_t)delta>*max_error)*max_error=(uint32_t)delta;
    return (uint32_t)delta<=1u;
}
int main(void)
{
    static const int16_t edge[]={INT16_MIN,-32767,-1,0,1,32766,INT16_MAX};
    int16_t a[2],b[2],zero[2]={0,0},out=123; uint32_t max_error=0,seed=UINT32_C(0x543C05),n; size_t i,j,k,l;
    a[0]=1;a[1]=0;b[0]=1;b[1]=0;CHECK(geomaris_vector_cosine2_q(a,b,&out)&&out==INT16_MAX);
    b[0]=-1;b[1]=0;CHECK(geomaris_vector_cosine2_q(a,b,&out)&&out==INT16_MIN);
    b[0]=0;b[1]=1;CHECK(geomaris_vector_cosine2_q(a,b,&out)&&out==0);
    a[0]=1;a[1]=0;b[0]=1;b[1]=1;CHECK(check(a,b,&max_error));
    out=123;CHECK(!geomaris_vector_cosine2_q(zero,b,&out)&&out==123);
    CHECK(!geomaris_vector_cosine2_q(a,zero,&out)&&out==123);
    CHECK(!geomaris_vector_cosine2_q(NULL,b,&out)&&out==123);
    CHECK(!geomaris_vector_cosine2_q(a,NULL,&out)&&out==123);
    CHECK(!geomaris_vector_cosine2_q(a,b,NULL));

    for(i=0;i<7u;++i)for(j=0;j<7u;++j)for(k=0;k<7u;++k)for(l=0;l<7u;++l){
        a[0]=edge[i];a[1]=edge[j];b[0]=edge[k];b[1]=edge[l];
        if((a[0]||a[1])&&(b[0]||b[1]))CHECK(check(a,b,&max_error));
    }
    for(i=0;i<289u;++i)for(j=0;j<289u;++j){
        a[0]=(int16_t)((int32_t)(i/17u)-8);a[1]=(int16_t)((int32_t)(i%17u)-8);
        b[0]=(int16_t)((int32_t)(j/17u)-8);b[1]=(int16_t)((int32_t)(j%17u)-8);
        if((a[0]||a[1])&&(b[0]||b[1]))CHECK(check(a,b,&max_error));
    }
    for(i=0;i<4u;++i)for(j=0;
#ifdef GEOMARIS_EMBEDDED_TEST
        j<8192u;
#else
        j<65536u;
#endif
        ++j){
        int32_t v=(int32_t)j-32768;
        if(i<2u){a[0]=i==0u?(int16_t)v:12345;a[1]=i==1u?(int16_t)v:-23456;b[0]=2345;b[1]=-5432;}
        else{a[0]=12345;a[1]=-23456;b[0]=i==2u?(int16_t)v:2345;b[1]=i==3u?(int16_t)v:-5432;}
        if((a[0]||a[1])&&(b[0]||b[1]))CHECK(check(a,b,&max_error));
    }
    for(n=0u;
#ifdef GEOMARIS_EMBEDDED_TEST
        n<100000u;
#else
        n<500000u;
#endif
        ++n){int16_t ab,ba;
        a[0]=as_i16(next(&seed));a[1]=as_i16(next(&seed));b[0]=as_i16(next(&seed));b[1]=as_i16(next(&seed));
        if((a[0]||a[1])&&(b[0]||b[1])){CHECK(check(a,b,&max_error));CHECK(geomaris_vector_cosine2_q(a,b,&ab)&&geomaris_vector_cosine2_q(b,a,&ba)&&ab==ba);}
    }
    printf("maximum_error_q15=%lu\n",(unsigned long)max_error);
    return max_error<=1u?0:1;
}
