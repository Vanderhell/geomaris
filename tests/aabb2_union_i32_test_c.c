#include "geomaris/geomaris_aabb2_union_i32.h"
#include <assert.h>
#include <stdint.h>

static uint32_t state = UINT32_C(0x1903aabb);
static uint32_t next_u32(void)
{
    state ^= state << 13; state ^= state >> 17; state ^= state << 5;
    return state;
}
static int32_t signed_value(void)
{
    const uint32_t u = next_u32();
    if (u <= (uint32_t)INT32_MAX) return (int32_t)u;
    return (int32_t)(-(int32_t)(UINT32_MAX - u) - 1);
}
static int32_t min32(int32_t a, int32_t b) { return a < b ? a : b; }
static int32_t max32(int32_t a, int32_t b) { return a > b ? a : b; }

int main(void)
{
    int32_t boxes[225][4], out[4]; unsigned n = 0;
    for (int32_t x0=-2;x0<=2;++x0) for(int32_t y0=-2;y0<=2;++y0)
    for (int32_t x1=x0;x1<=2;++x1) for(int32_t y1=y0;y1<=2;++y1) {
        boxes[n][0]=x0; boxes[n][1]=y0; boxes[n][2]=x1; boxes[n][3]=y1; ++n;
    }
    for(unsigned i=0;i<n;++i) for(unsigned j=0;j<n;++j) {
        const int32_t *a=boxes[i], *b=boxes[j];
        assert(geomaris_aabb2_union_i32(a[0],a[1],a[2],a[3],b[0],b[1],b[2],b[3],out));
        assert(out[0]==min32(a[0],b[0]) && out[1]==min32(a[1],b[1]) &&
               out[2]==max32(a[2],b[2]) && out[3]==max32(a[3],b[3]));
    }
    for(unsigned i=0;i<100000;++i) {
        int32_t v[8]; for(unsigned k=0;k<8;++k) v[k]=signed_value();
        const int32_t ax0=min32(v[0],v[2]), ax1=max32(v[0],v[2]);
        const int32_t ay0=min32(v[1],v[3]), ay1=max32(v[1],v[3]);
        const int32_t bx0=min32(v[4],v[6]), bx1=max32(v[4],v[6]);
        const int32_t by0=min32(v[5],v[7]), by1=max32(v[5],v[7]);
        assert(geomaris_aabb2_union_i32(ax0,ay0,ax1,ay1,bx0,by0,bx1,by1,out));
        assert(out[0]==min32(ax0,bx0) && out[1]==min32(ay0,by0) &&
               out[2]==max32(ax1,bx1) && out[3]==max32(ay1,by1));
    }
    out[0]=11;out[1]=12;out[2]=13;out[3]=14;
    assert(!geomaris_aabb2_union_i32(2,0,1,1,0,0,1,1,out));
    assert(out[0]==11&&out[1]==12&&out[2]==13&&out[3]==14);
    assert(!geomaris_aabb2_union_i32(0,0,1,1,0,0,1,1,0));
    assert(geomaris_aabb2_union_i32(INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN,
                              INT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX,out));
    assert(out[0]==INT32_MIN&&out[1]==INT32_MIN&&out[2]==INT32_MAX&&out[3]==INT32_MAX);
    return 0;
}
