#include <geomaris/geomaris_vector_cosine3_q.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
static uint32_t next(uint32_t *s) { *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }
static int16_t as_i16(uint32_t x) { int32_t v=(int32_t)(x&UINT32_C(0xffff)); if(v>=32768)v-=65536; return (int16_t)v; }
static int16_t oracle(const int16_t a[3],const int16_t b[3])
{
    int64_t dot=0; long double na=0,nb=0,raw,mag,base; uint64_t q; unsigned i;
    for(i=0;i<3u;++i){dot+=(int64_t)a[i]*b[i];na+=(long double)a[i]*a[i];nb+=(long double)b[i]*b[i];}
    raw=(long double)dot*32768.0L/sqrtl(na*nb);mag=fabsl(raw);base=floorl(mag);q=(uint64_t)base;
    if(mag-base>0.5L||(mag-base==0.5L&&(q&1u)))++q;
    if(dot<0)return q>=32768u?INT16_MIN:(int16_t)-(int32_t)q;
    return q>=32767u?INT16_MAX:(int16_t)q;
}
static int check(const int16_t a[3],const int16_t b[3],uint32_t *maxe)
{
    int16_t got; int32_t d;
    if(!geomaris_vector_cosine3_q(a,b,&got))return 0;
    d=(int32_t)got-oracle(a,b);if(d<0)d=-d;if((uint32_t)d>*maxe)*maxe=(uint32_t)d;return (uint32_t)d<=1u;
}
int main(void)
{
    static const int16_t edge[]={INT16_MIN,-1,0,1,INT16_MAX};
    int16_t a[3],b[3],zero[3]={0,0,0},out=123; uint32_t maxe=0,seed=UINT32_C(0x544C05),n; size_t i,j,k,l,m,r;
    a[0]=1;a[1]=a[2]=0;b[0]=1;b[1]=b[2]=0;CHECK(geomaris_vector_cosine3_q(a,b,&out)&&out==INT16_MAX);
    b[0]=-1;CHECK(geomaris_vector_cosine3_q(a,b,&out)&&out==INT16_MIN);
    b[0]=0;b[1]=1;CHECK(geomaris_vector_cosine3_q(a,b,&out)&&out==0);
    a[0]=1;a[1]=a[2]=0;b[0]=1;b[1]=1;b[2]=0;CHECK(check(a,b,&maxe));
    out=123;CHECK(!geomaris_vector_cosine3_q(zero,b,&out)&&out==123);CHECK(!geomaris_vector_cosine3_q(a,zero,&out)&&out==123);
    CHECK(!geomaris_vector_cosine3_q(NULL,b,&out)&&out==123);CHECK(!geomaris_vector_cosine3_q(a,NULL,&out)&&out==123);CHECK(!geomaris_vector_cosine3_q(a,b,NULL));
    for(i=0;i<5u;++i)for(j=0;j<5u;++j)for(k=0;k<5u;++k)for(l=0;l<5u;++l)for(m=0;m<5u;++m)for(r=0;r<5u;++r){
        a[0]=edge[i];a[1]=edge[j];a[2]=edge[k];b[0]=edge[l];b[1]=edge[m];b[2]=edge[r];
        if((a[0]||a[1]||a[2])&&(b[0]||b[1]||b[2]))CHECK(check(a,b,&maxe));
    }
    for(i=0;i<729u;++i)for(j=0;j<729u;++j){
        a[0]=(int16_t)((int32_t)(i/81u)-4);a[1]=(int16_t)((int32_t)((i/9u)%9u)-4);a[2]=(int16_t)((int32_t)(i%9u)-4);
        b[0]=(int16_t)((int32_t)(j/81u)-4);b[1]=(int16_t)((int32_t)((j/9u)%9u)-4);b[2]=(int16_t)((int32_t)(j%9u)-4);
        if((a[0]||a[1]||a[2])&&(b[0]||b[1]||b[2]))CHECK(check(a,b,&maxe));
    }
    for(i=0;i<6u;++i)for(j=0;
#ifdef GEOMARIS_EMBEDDED_TEST
        j<8192u;
#else
        j<65536u;
#endif
        ++j){
        int32_t v=(int32_t)j-32768;
        a[0]=a[1]=a[2]=1234;b[0]=b[1]=b[2]=-2345;
        if(i<3u)a[i]=(int16_t)v;else b[i-3u]=(int16_t)v;
        if((a[0]||a[1]||a[2])&&(b[0]||b[1]||b[2]))CHECK(check(a,b,&maxe));
    }
    for(n=0u;
#ifdef GEOMARIS_EMBEDDED_TEST
        n<100000u;
#else
        n<400000u;
#endif
        ++n){int16_t ab,ba;
        for(i=0;i<3u;++i){a[i]=as_i16(next(&seed));b[i]=as_i16(next(&seed));}
        if((a[0]||a[1]||a[2])&&(b[0]||b[1]||b[2])){CHECK(check(a,b,&maxe));CHECK(geomaris_vector_cosine3_q(a,b,&ab)&&geomaris_vector_cosine3_q(b,a,&ba)&&ab==ba);}
    }
    printf("maximum_error_q15=%lu\n",(unsigned long)maxe);return maxe<=1u?0:1;
}
