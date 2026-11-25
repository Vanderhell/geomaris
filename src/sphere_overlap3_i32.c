#include "geomaris/geomaris_sphere_overlap3_i32.h"
typedef struct { uint64_t hi,lo; } u128_pair;
static u128_pair square_u33(uint64_t x)
{
    uint64_t lo=(uint64_t)(uint32_t)x, hi=x>>32;
    u128_pair r={hi*hi,lo*lo};
    if(hi!=0u){
        uint64_t cross=lo<<33;
        uint64_t before=r.lo;
        r.lo+=cross;
        r.hi+=(lo>>31)+(r.lo<before?1u:0u);
    }
    return r;
}
static u128_pair add(u128_pair a,u128_pair b)
{
    u128_pair r;
    r.lo=a.lo+b.lo;
    r.hi=a.hi+b.hi+(r.lo<a.lo?1u:0u);
    return r;
}
static int le(u128_pair a,u128_pair b){return a.hi<b.hi||(a.hi==b.hi&&a.lo<=b.lo);}
static uint64_t square_delta(int32_t a,int32_t b)
{
    int64_t d=(int64_t)a-(int64_t)b;
    uint64_t m=d<0?(uint64_t)(-d):(uint64_t)d;
    return m*m;
}
bool geomaris_sphere_overlap3_i32(int32_t ax,int32_t ay,int32_t az,uint32_t ar,
                            int32_t bx,int32_t by,int32_t bz,uint32_t br)
{
    const uint64_t radius=(uint64_t)ar+(uint64_t)br;
    u128_pair d={0u,square_delta(ax,bx)};
    d=add(d,(u128_pair){0u,square_delta(ay,by)});
    d=add(d,(u128_pair){0u,square_delta(az,bz)});
    return le(d,square_u33(radius));
}
