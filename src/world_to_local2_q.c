#include "geomaris/geomaris_world_to_local2_q.h"
#include "geomaris_internal/checked_sub_i64.h"
#include <limits.h>
#include <stddef.h>

typedef struct { uint64_t hi, lo; } u128_pair;

static uint64_t mag_i64(int64_t v)
{
    return v < 0 ? (uint64_t)(-(v + 1)) + 1u : (uint64_t)v;
}

static int cmp128(u128_pair a, u128_pair b)
{
    if (a.hi != b.hi) return a.hi < b.hi ? -1 : 1;
    if (a.lo != b.lo) return a.lo < b.lo ? -1 : 1;
    return 0;
}

static u128_pair add128(u128_pair a, u128_pair b)
{
    u128_pair r;
    r.lo = a.lo + b.lo;
    r.hi = a.hi + b.hi + (r.lo < a.lo ? 1u : 0u);
    return r;
}

static u128_pair sub128(u128_pair a, u128_pair b)
{
    u128_pair r;
    r.lo = a.lo - b.lo;
    r.hi = a.hi - b.hi - (a.lo < b.lo ? 1u : 0u);
    return r;
}

static u128_pair shl128(u128_pair a, unsigned n)
{
    u128_pair r;
    if (n == 0u) return a;
    r.hi = (a.hi << n) | (a.lo >> (64u-n));
    r.lo = a.lo << n;
    return r;
}

static bool divide128(u128_pair n, uint64_t d, uint64_t *qout, uint64_t *rout)
{
    uint64_t q=0u,r=0u;
    unsigned bit;
    for(bit=128u;bit>0u;--bit){
        const unsigned i=bit-1u;
        const uint64_t b=i>=64u?((n.hi>>(i-64u))&1u):((n.lo>>i)&1u);
        r=r*2u+b;
        if(r>=d){r-=d;if(i>=32u)return false;q|=UINT64_C(1)<<i;}
    }
    *qout=q;*rout=r;return true;
}

static bool solve_coordinate(int64_t a, int64_t x, int64_t b, int64_t y,
                             int64_t determinant, unsigned f, int32_t *out)
{
    const int64_t p0=a*x,p1=b*y;
    const u128_pair m0={0u,mag_i64(p0)},m1={0u,mag_i64(p1)};
    u128_pair numerator;
    bool negative;
    uint64_t q,r,d=mag_i64(determinant);
    if((p0<0)==(p1<0)){numerator=add128(m0,m1);negative=p0<0;}
    else if(cmp128(m0,m1)>=0){numerator=sub128(m0,m1);negative=p0<0;}
    else{numerator=sub128(m1,m0);negative=p1<0;}
    numerator=shl128(numerator,f);
    negative=(numerator.hi==0u&&numerator.lo==0u)?false:(negative!=(determinant<0));
    if(!divide128(numerator,d,&q,&r))return false;
    if(r>d-r||(r==d-r&&(q&1u)!=0u))++q;
    if((!negative&&q>INT32_MAX)||(negative&&q>(UINT64_C(1)<<31)))return false;
    if(negative&&q==(UINT64_C(1)<<31))*out=INT32_MIN;
    else *out=negative?-(int32_t)q:(int32_t)q;
    return true;
}

bool geomaris_world_to_local2_q(const geomaris_matrix2_q *local_to_world_matrix,
                          const int32_t translation[2], const int32_t world[2],
                          unsigned fractional_bits, int32_t local[2])
{
    geomaris_matrix2_q m;
    int32_t t[2],w[2],result[2];
    int64_t dx,dy,p0,p1,det;
    if(local_to_world_matrix==NULL||translation==NULL||world==NULL||local==NULL||fractional_bits>31u)return false;
    m=*local_to_world_matrix;t[0]=translation[0];t[1]=translation[1];w[0]=world[0];w[1]=world[1];
    dx=(int64_t)w[0]-t[0];dy=(int64_t)w[1]-t[1];
    p0=(int64_t)m.element[0]*m.element[3];p1=(int64_t)m.element[1]*m.element[2];
    if(!geomaris_checked_sub_i64(p0,p1,&det)||det==0)return false;
    if(!solve_coordinate(m.element[3],dx,-(int64_t)m.element[1],dy,det,fractional_bits,&result[0])||
       !solve_coordinate(-(int64_t)m.element[2],dx,m.element[0],dy,det,fractional_bits,&result[1]))return false;
    local[0]=result[0];local[1]=result[1];return true;
}
