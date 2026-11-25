#include "geomaris_internal/matrix2_is_singular_q.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
static uint32_t next(uint32_t *s) { *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }
static int32_t as_i32(uint32_t x) { return x<=(uint32_t)INT32_MAX?(int32_t)x:(int32_t)((int64_t)x-INT64_C(4294967296)); }
static bool oracle(const geomaris_matrix2_q *m) { return (int64_t)m->element[0]*m->element[3]==(int64_t)m->element[1]*m->element[2]; }

int main(void)
{
    static const int32_t edge[]={INT32_MIN,INT32_MIN+1,-32768,-1,0,1,32767,INT32_MAX-1,INT32_MAX};
    geomaris_matrix2_q m={{0,0,0,0}}; bool result=true; size_t i,j,k,l; uint32_t seed=UINT32_C(0x53951A),n;
    CHECK(!geomaris_matrix2_is_singular_q(NULL,&result)&&result);
    CHECK(!geomaris_matrix2_is_singular_q(&m,NULL));
    for(i=0;i<sizeof edge/sizeof edge[0];++i) for(j=0;j<sizeof edge/sizeof edge[0];++j)
        for(k=0;k<sizeof edge/sizeof edge[0];++k) for(l=0;l<sizeof edge/sizeof edge[0];++l) {
            m=(geomaris_matrix2_q){{edge[i],edge[j],edge[k],edge[l]}};
            CHECK(geomaris_matrix2_is_singular_q(&m,&result)); CHECK(result==oracle(&m));
        }
    for(i=0;i<17u;++i) for(j=0;j<17u;++j) for(k=0;k<17u;++k) for(l=0;l<17u;++l) {
        m=(geomaris_matrix2_q){{(int32_t)i-8,(int32_t)j-8,(int32_t)k-8,(int32_t)l-8}};
        CHECK(geomaris_matrix2_is_singular_q(&m,&result)); CHECK(result==oracle(&m));
    }
    for(n=0;n<500000u;++n) {
        m=(geomaris_matrix2_q){{as_i32(next(&seed)),as_i32(next(&seed)),as_i32(next(&seed)),as_i32(next(&seed))}};
        CHECK(geomaris_matrix2_is_singular_q(&m,&result)); CHECK(result==oracle(&m));
    }
    for(n=0;n<100000u;++n) {
        int32_t x=as_i32(next(&seed))/2,y=as_i32(next(&seed))/2;
        /* Construct exact rank-one rows without multiplying into int32 output: [x,y], [2x,2y] when in range. */
        m=(geomaris_matrix2_q){{x,y,2*x,2*y}};
        CHECK(geomaris_matrix2_is_singular_q(&m,&result)&&result);
    }
    m=(geomaris_matrix2_q){{INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN}};
    CHECK(geomaris_matrix2_is_singular_q(&m,&result)&&result);
    m=(geomaris_matrix2_q){{INT32_MIN,INT32_MAX,INT32_MAX,INT32_MIN}};
    CHECK(geomaris_matrix2_is_singular_q(&m,&result)&&result==oracle(&m));
    return 0;
}
