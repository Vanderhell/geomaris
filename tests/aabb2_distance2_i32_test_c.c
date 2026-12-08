#include <geomaris/geomaris_aabb2_distance2_i32.h>
#include <assert.h>
#include <stdint.h>

static uint32_t state=UINT32_C(0x51905abb);
static uint32_t next_u32(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int32_t signed_value(void){uint32_t u=next_u32();if(u<=(uint32_t)INT32_MAX)return (int32_t)u;return (int32_t)(-(int32_t)(UINT32_MAX-u)-1);}
static int32_t min32(int32_t a,int32_t b){return a<b?a:b;}
static int32_t max32(int32_t a,int32_t b){return a>b?a:b;}
static uint64_t oracle_gap(int32_t amin,int32_t amax,int32_t bmin,int32_t bmax)
{
    if(amax<bmin)return (uint64_t)((int64_t)bmin-amax);
    if(bmax<amin)return (uint64_t)((int64_t)amin-bmax);
    return 0;
}
static int oracle(const int32_t *a,const int32_t *b,uint64_t *out)
{
    uint64_t x=oracle_gap(a[0],a[2],b[0],b[2]),y=oracle_gap(a[1],a[3],b[1],b[3]);
    uint64_t xx=x*x, yy=y*y;if(UINT64_MAX-xx<yy)return 0;*out=xx+yy;return 1;
}
int main(void)
{
    int32_t boxes[225][4];unsigned n=0;
    for(int32_t x0=-2;x0<=2;++x0)for(int32_t y0=-2;y0<=2;++y0)
    for(int32_t x1=x0;x1<=2;++x1)for(int32_t y1=y0;y1<=2;++y1){boxes[n][0]=x0;boxes[n][1]=y0;boxes[n][2]=x1;boxes[n][3]=y1;++n;}
    for(unsigned i=0;i<n;++i)for(unsigned j=0;j<n;++j){uint64_t got=123,expected=0;int ok=oracle(boxes[i],boxes[j],&expected);int actual=geomaris_aabb2_distance2_i32(boxes[i][0],boxes[i][1],boxes[i][2],boxes[i][3],boxes[j][0],boxes[j][1],boxes[j][2],boxes[j][3],&got);assert(actual==ok);if(ok)assert(got==expected);}
    for(unsigned i=0;i<100000;++i){int32_t v[8],a[4],b[4];uint64_t got=99,expected=0;for(unsigned k=0;k<8;++k)v[k]=signed_value();a[0]=min32(v[0],v[2]);a[1]=min32(v[1],v[3]);a[2]=max32(v[0],v[2]);a[3]=max32(v[1],v[3]);b[0]=min32(v[4],v[6]);b[1]=min32(v[5],v[7]);b[2]=max32(v[4],v[6]);b[3]=max32(v[5],v[7]);int ok=oracle(a,b,&expected);int actual=geomaris_aabb2_distance2_i32(a[0],a[1],a[2],a[3],b[0],b[1],b[2],b[3],&got);assert(actual==ok);if(ok)assert(got==expected);}
    {uint64_t out=77;assert(!geomaris_aabb2_distance2_i32(INT32_MIN,INT32_MIN,INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX,INT32_MAX,INT32_MAX,&out));assert(out==77);assert(!geomaris_aabb2_distance2_i32(0,0,1,1,0,0,1,1,0));}
    return 0;
}
