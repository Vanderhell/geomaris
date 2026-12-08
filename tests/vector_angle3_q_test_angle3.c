#include <geomaris/geomaris_vector_angle3_q.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
static uint32_t next(uint32_t *s) { *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }
static int16_t as_i16(uint32_t x) { int32_t v=(int32_t)(x&UINT32_C(0xffff)); if(v>=32768) v-=65536; return (int16_t)v; }
static int check(const int16_t a[3],const int16_t b[3],uint32_t *maximum_error)
{
    const double pi=3.14159265358979323846264338327950288;
    int64_t dot=0,cross[3]; double sine_sq=0.0,exact; int64_t expected,delta; uint32_t actual; size_t i;
    for(i=0;i<3u;++i) dot+=(int64_t)a[i]*b[i];
    cross[0]=(int64_t)a[1]*b[2]-(int64_t)a[2]*b[1];
    cross[1]=(int64_t)a[2]*b[0]-(int64_t)a[0]*b[2];
    cross[2]=(int64_t)a[0]*b[1]-(int64_t)a[1]*b[0];
    for(i=0;i<3u;++i) sine_sq+=(double)cross[i]*(double)cross[i];
    exact=atan2(sqrt(sine_sq),(double)dot)/(2.0*pi)*4294967296.0;
    expected=(int64_t)llround(exact);
    if(!geomaris_vector_angle3_q(a,b,&actual)||actual>UINT32_C(0x80000000)) return 0;
    delta=(int64_t)actual-expected; if(delta<0)delta=-delta;
    if((uint64_t)delta>*maximum_error)*maximum_error=(uint32_t)delta;
    return (uint64_t)delta<=64u;
}
int main(void)
{
    static const int16_t edge[]={INT16_MIN,-32767,-1,0,1,32766,INT16_MAX};
    static const int16_t small[]={-2,-1,0,1,2};
    int16_t a[3],b[3],zero[3]={0,0,0},axis_x[3]={1,0,0},axis_y[3]={0,1,0},axis_nx[3]={-1,0,0};
    uint32_t out=123u,max_error=0u,state=UINT32_C(0x542A36E),n; size_t i,j,k,l,m,o;
    CHECK(geomaris_vector_angle3_q(axis_x,axis_x,&out)&&out==0u);
    CHECK(geomaris_vector_angle3_q(axis_x,axis_y,&out)); CHECK((int64_t)out-(INT64_C(1)<<30)<=64 && (int64_t)out-(INT64_C(1)<<30)>=-64);
    CHECK(geomaris_vector_angle3_q(axis_x,axis_nx,&out)&&out==UINT32_C(0x80000000));
    a[0]=1;a[1]=0;a[2]=0;b[0]=1;b[1]=1;b[2]=1; CHECK(check(a,b,&max_error));
    out=123u; CHECK(!geomaris_vector_angle3_q(zero,axis_x,&out)&&out==123u);
    CHECK(!geomaris_vector_angle3_q(axis_x,zero,&out)&&out==123u);
    CHECK(!geomaris_vector_angle3_q(NULL,axis_x,&out)&&out==123u);
    CHECK(!geomaris_vector_angle3_q(axis_x,NULL,&out)&&out==123u);
    CHECK(!geomaris_vector_angle3_q(axis_x,axis_y,NULL));

    /* Every combination of seven signed endpoints for both vectors. */
    for(i=0;i<7u;++i)for(j=0;j<7u;++j)for(k=0;k<7u;++k)
        for(l=0;l<7u;++l)for(m=0;m<7u;++m)for(o=0;o<7u;++o){
            a[0]=edge[i];a[1]=edge[j];a[2]=edge[k];b[0]=edge[l];b[1]=edge[m];b[2]=edge[o];
            if((a[0]||a[1]||a[2])&&(b[0]||b[1]||b[2])) CHECK(check(a,b,&max_error));
        }
    /* Exhaust the complete small planar vector-pair domain. */
    for(i=0;i<289u;++i)for(j=0;j<289u;++j){
        a[0]=(int16_t)((int32_t)(i/17u)-8);a[1]=(int16_t)((int32_t)(i%17u)-8);a[2]=0;
        b[0]=(int16_t)((int32_t)(j/17u)-8);b[1]=(int16_t)((int32_t)(j%17u)-8);b[2]=0;
        if((a[0]||a[1])&&(b[0]||b[1])) CHECK(check(a,b,&max_error));
    }
    /* Exhaust bounded 3D inputs against a second bounded 3D domain. */
    for(i=0;i<4913u;++i)for(j=0;j<125u;++j){
        a[0]=(int16_t)((int32_t)(i/289u)-8);a[1]=(int16_t)((int32_t)((i/17u)%17u)-8);a[2]=(int16_t)((int32_t)(i%17u)-8);
        b[0]=small[j/25u];b[1]=small[(j/5u)%5u];b[2]=small[j%5u];
        if((a[0]||a[1]||a[2])&&(b[0]||b[1]||b[2])) CHECK(check(a,b,&max_error));
    }
    for(n=0u;
#ifdef GEOMARIS_EMBEDDED_TEST
        n<100000u;
#else
        n<500000u;
#endif
        ++n){
        uint32_t ab,ba;
        for(i=0;i<3u;++i){a[i]=as_i16(next(&state));b[i]=as_i16(next(&state));}
        if((a[0]==0&&a[1]==0&&a[2]==0)||(b[0]==0&&b[1]==0&&b[2]==0))continue;
        CHECK(check(a,b,&max_error));CHECK(check(b,a,&max_error));
        CHECK(geomaris_vector_angle3_q(a,b,&ab)&&geomaris_vector_angle3_q(b,a,&ba)&&ab==ba);
    }
    printf("maximum_error_q0_32=%lu\n",(unsigned long)max_error);
    return max_error<=64u?0:1;
}
