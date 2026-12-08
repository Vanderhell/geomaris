#include <geomaris/geomaris_vector_angle2_q.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <math.h>
#include <stdio.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
static uint32_t next(uint32_t *s) { *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }
static int16_t as_i16(uint32_t x) { int32_t v=(int32_t)(x&UINT32_C(0xffff)); if(v>=32768) v-=65536; return (int16_t)v; }
static int within(uint32_t a,uint32_t b) { int64_t d=(int64_t)a-b; if(d<0)d=-d; return d<=64; }
static int check(const int16_t a[2],const int16_t b[2],uint32_t *maximum_error)
{
    const double pi=3.14159265358979323846264338327950288;
    int64_t dot=(int64_t)a[0]*b[0]+(int64_t)a[1]*b[1];
    int64_t cross=(int64_t)a[0]*b[1]-(int64_t)a[1]*b[0];
    uint64_t abs_cross; double exact; int64_t expected,delta; uint32_t actual;
    if(cross<0) cross=-cross;
    abs_cross=(uint64_t)cross;
    exact=atan2((double)abs_cross,(double)dot)/(2.0*pi)*4294967296.0;
    expected=(int64_t)llround(exact);
    if(!geomaris_vector_angle2_q(a,b,&actual)||actual>UINT32_C(0x80000000)) return 0;
    delta=(int64_t)actual-expected; if(delta<0) delta=-delta;
    if((uint64_t)delta>*maximum_error) *maximum_error=(uint32_t)delta;
    return (uint64_t)delta<=UINT64_C(64);
}
int main(void)
{
    static const int16_t edge[]={INT16_MIN,-32767,-1,0,1,32766,INT16_MAX};
    static const int16_t axis_x[2]={1,0},axis_y[2]={0,1},axis_nx[2]={-1,0};
    int16_t a[2],b[2],zero[2]={0,0}; uint32_t output=123u,maximum_error=0u,seed=UINT32_C(0x541A26E),n;
    size_t i,j,k,l;
    CHECK(geomaris_vector_angle2_q(axis_x,axis_x,&output)&&output==0u);
    CHECK(geomaris_vector_angle2_q(axis_x,axis_y,&output)&&within(output,UINT32_C(0x40000000)));
    CHECK(geomaris_vector_angle2_q(axis_x,axis_nx,&output)&&output==UINT32_C(0x80000000));
    a[0]=1;a[1]=1; CHECK(geomaris_vector_angle2_q(axis_x,a,&output)); CHECK(within(output,UINT32_C(0x20000000)));
    output=123u; CHECK(!geomaris_vector_angle2_q(zero,axis_x,&output)&&output==123u);
    CHECK(!geomaris_vector_angle2_q(axis_x,zero,&output)&&output==123u);
    CHECK(!geomaris_vector_angle2_q(NULL,axis_x,&output)&&output==123u);
    CHECK(!geomaris_vector_angle2_q(axis_x,NULL,&output)&&output==123u);
    CHECK(!geomaris_vector_angle2_q(axis_x,axis_y,NULL));

    for(i=0;i<sizeof edge/sizeof edge[0];++i) for(j=0;j<sizeof edge/sizeof edge[0];++j)
        for(k=0;k<sizeof edge/sizeof edge[0];++k) for(l=0;l<sizeof edge/sizeof edge[0];++l) {
            a[0]=edge[i];a[1]=edge[j];b[0]=edge[k];b[1]=edge[l];
            if((a[0]!=0||a[1]!=0)&&(b[0]!=0||b[1]!=0)) CHECK(check(a,b,&maximum_error));
        }
    for(i=0;i<289u;++i) for(j=0;j<289u;++j) {
        a[0]=(int16_t)((int32_t)(i/17u)-8); a[1]=(int16_t)((int32_t)(i%17u)-8);
        b[0]=(int16_t)((int32_t)(j/17u)-8); b[1]=(int16_t)((int32_t)(j%17u)-8);
        if((a[0]!=0||a[1]!=0)&&(b[0]!=0||b[1]!=0)) CHECK(check(a,b,&maximum_error));
    }
    for(n=0u;
#ifdef GEOMARIS_EMBEDDED_TEST
        n<100000u;
#else
        n<1000000u;
#endif
        ++n) {
        uint32_t ab,ba;
        a[0]=as_i16(next(&seed));a[1]=as_i16(next(&seed));b[0]=as_i16(next(&seed));b[1]=as_i16(next(&seed));
        if((a[0]==0&&a[1]==0)||(b[0]==0&&b[1]==0)) continue;
        CHECK(check(a,b,&maximum_error)); CHECK(check(b,a,&maximum_error));
        CHECK(geomaris_vector_angle2_q(a,b,&ab)&&geomaris_vector_angle2_q(b,a,&ba)&&ab==ba);
    }
    printf("maximum_error_q0_32=%lu\n",(unsigned long)maximum_error);
    return maximum_error<=64u?0:1;
}
