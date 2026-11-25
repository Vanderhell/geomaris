#include "geomaris/geomaris_sphere_contains3_i32.h"
static uint64_t square_delta(int32_t a,int32_t b)
{
    int64_t d=(int64_t)a-(int64_t)b;
    uint64_t m=d<0?(uint64_t)(-d):(uint64_t)d;
    return m*m;
}
bool geomaris_sphere_contains3_i32(int32_t cx,int32_t cy,int32_t cz,uint32_t r,
                             int32_t x,int32_t y,int32_t z)
{
    uint64_t budget=(uint64_t)r*(uint64_t)r;
    uint64_t q=square_delta(cx,x);if(q>budget)return false;budget-=q;
    q=square_delta(cy,y);if(q>budget)return false;budget-=q;
    q=square_delta(cz,z);return q<=budget;
}
