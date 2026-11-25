#include "geomaris/geomaris_matrix2_condition_hint_q.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static uint32_t next(uint32_t *s) { *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }
static unsigned failures;
static int32_t as_i32(uint32_t x) { return x<=(uint32_t)INT32_MAX?(int32_t)x:(int32_t)((int64_t)x-INT64_C(4294967296)); }
static uint64_t abs_i32(int32_t x) { return x<0?(uint64_t)(-(int64_t)x):(uint64_t)x; }
static uint64_t round_even(uint64_t n,uint64_t d) { uint64_t q=n/d,r=n%d; if(2u*r>d||(2u*r==d&&(q&1u))) ++q; return q; }
static uint64_t oracle(const geomaris_matrix2_q *m)
{
    uint64_t max=0u,norm=0u; int64_t d; int64_t q[4]; size_t i; unsigned shift=0u;
    for(i=0;i<4u;++i) if(abs_i32(m->element[i])>max) max=abs_i32(m->element[i]);
    if(max==0u) return 0u;
    while((max>>shift)>32767u) ++shift;
    for(i=0;i<4u;++i) { uint64_t mag=abs_i32(m->element[i]); uint64_t value=mag>>shift; q[i]=m->element[i]<0?-(int64_t)value:(int64_t)value; norm+=(uint64_t)(q[i]*q[i]); }
    d=q[0]*q[3]-q[1]*q[2]; if(d<0) d=-d;
    return round_even((uint64_t)d*65536u,norm);
}
static void check_matrix(const geomaris_matrix2_q *m)
{
    uint16_t actual=UINT16_MAX; uint64_t expected=oracle(m);
    if(!geomaris_matrix2_condition_hint_q(m,&actual)||actual!=expected||actual>32768u) ++failures;
}

int main(void)
{
    static const int32_t edge[]={INT32_MIN,INT32_MIN+1,-32768,-1,0,1,32767,INT32_MAX-1,INT32_MAX};
    geomaris_matrix2_q m={{0,0,0,0}}; uint16_t out,sentinel=1234u; size_t i,j,k,l; uint32_t seed=UINT32_C(0x538C0D),n;
    CHECK(!geomaris_matrix2_condition_hint_q(NULL,&sentinel)&&sentinel==1234u);
    CHECK(!geomaris_matrix2_condition_hint_q(&m,NULL));
    m=(geomaris_matrix2_q){{0,0,0,0}}; check_matrix(&m); CHECK(geomaris_matrix2_condition_hint_q(&m,&out)&&out==0u);
    m=(geomaris_matrix2_q){{1,0,0,1}}; check_matrix(&m); CHECK(geomaris_matrix2_condition_hint_q(&m,&out)&&out==32768u);
    m=(geomaris_matrix2_q){{INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN}}; check_matrix(&m); CHECK(geomaris_matrix2_condition_hint_q(&m,&out)&&out==0u);
    m=(geomaris_matrix2_q){{INT32_MAX,0,0,1}}; check_matrix(&m); CHECK(geomaris_matrix2_condition_hint_q(&m,&out)&&out<=4u);
    /* All signed int32 endpoint combinations in the four matrix slots. */
    for(i=0;i<9u;++i) for(j=0;j<9u;++j) for(k=0;k<9u;++k) for(l=0;l<9u;++l) {
        m=(geomaris_matrix2_q){{edge[i],edge[j],edge[k],edge[l]}}; check_matrix(&m);
    }
    /* Exhaust a 4D small domain, including singular and near-singular shapes. */
    for(i=0;i<17u;++i) for(j=0;j<17u;++j) for(k=0;k<17u;++k) for(l=0;l<17u;++l) {
        m=(geomaris_matrix2_q){{(int32_t)i-8,(int32_t)j-8,(int32_t)k-8,(int32_t)l-8}}; check_matrix(&m);
    }
    /* Every signed16 value in each slot with nontrivial context. */
    for(i=0;i<4u;++i) for(j=0;j<65536u;++j) {
        int32_t x=(int32_t)j-32768; m=(geomaris_matrix2_q){{12345,-23456,1729,3011}}; m.element[i]=x; check_matrix(&m);
    }
    for(n=0;n<300000u;++n) {
        geomaris_matrix2_q transpose,row_swap,col_swap;
        m=(geomaris_matrix2_q){{as_i32(next(&seed)),as_i32(next(&seed)),as_i32(next(&seed)),as_i32(next(&seed))}};
        check_matrix(&m);
        transpose=(geomaris_matrix2_q){{m.element[0],m.element[2],m.element[1],m.element[3]}};
        row_swap=(geomaris_matrix2_q){{m.element[2],m.element[3],m.element[0],m.element[1]}};
        col_swap=(geomaris_matrix2_q){{m.element[1],m.element[0],m.element[3],m.element[2]}};
        CHECK(geomaris_matrix2_condition_hint_q(&m,&out));
        { uint16_t t; CHECK(geomaris_matrix2_condition_hint_q(&transpose,&t)&&t==out); CHECK(geomaris_matrix2_condition_hint_q(&row_swap,&t)&&t==out); CHECK(geomaris_matrix2_condition_hint_q(&col_swap,&t)&&t==out); }
    }
    CHECK(failures==0u);
    return 0;
}
