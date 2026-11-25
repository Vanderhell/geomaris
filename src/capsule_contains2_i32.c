#include "geomaris/geomaris_capsule_contains2_i32.h"

typedef struct { uint32_t w[6]; } u192;
typedef struct { int sign; u192 mag; } s192;

static int cmp(u192 a,u192 b)
{
    for(int i=5;i>=0;--i) if(a.w[i]!=b.w[i]) return a.w[i]<b.w[i]?-1:1;
    return 0;
}
static u192 from_u64(uint64_t x)
{
    u192 r={{(uint32_t)x,(uint32_t)(x>>32),0u,0u,0u,0u}}; return r;
}
static u192 add(u192 a,u192 b)
{
    u192 r; uint64_t c=0;
    for(unsigned i=0;i<6;++i){uint64_t t=(uint64_t)a.w[i]+b.w[i]+c;r.w[i]=(uint32_t)t;c=t>>32;}
    return r;
}
static u192 sub(u192 a,u192 b)
{
    u192 r; uint64_t borrow=0;
    for(unsigned i=0;i<6;++i){uint64_t av=a.w[i],bv=(uint64_t)b.w[i]+borrow;r.w[i]=(uint32_t)(av-bv);borrow=av<bv;}
    return r;
}
static u192 mul65(u192 a,u192 b)
{
    u192 r={{0u,0u,0u,0u,0u,0u}};
    for(unsigned i=0;i<3;++i){
        uint64_t carry=0;
        for(unsigned j=0;j<3;++j){uint64_t t=(uint64_t)a.w[i]*b.w[j]+r.w[i+j]+carry;r.w[i+j]=(uint32_t)t;carry=t>>32;}
        for(unsigned k=i+3;carry!=0u&&k<6;++k){uint64_t t=(uint64_t)r.w[k]+carry;r.w[k]=(uint32_t)t;carry=t>>32;}
    }
    return r;
}
static uint64_t abs64(int64_t x){return x<0?(uint64_t)(-x):(uint64_t)x;}
static s192 product(int64_t a,int64_t b)
{
    uint64_t x=abs64(a),y=abs64(b),p=x*y;
    s192 r; r.mag=from_u64(p);r.sign=p==0u?0:((a<0)!=(b<0)?-1:1);return r;
}
static s192 signed_sum(s192 a,s192 b)
{
    if(a.sign==0)return b;
    if(b.sign==0)return a;
    if(a.sign==b.sign){a.mag=add(a.mag,b.mag);return a;}
    {int c=cmp(a.mag,b.mag);if(c==0){s192 z={0,{{0u,0u,0u,0u,0u,0u}}};return z;}
     if(c>0){a.mag=sub(a.mag,b.mag);return a;}
     b.mag=sub(b.mag,a.mag);return b;}
}
static uint64_t square_delta(int64_t d){uint64_t m=abs64(d);return m*m;}
static int within_endpoint(int32_t x0,int32_t y0,int32_t px,int32_t py,uint64_t r2)
{
    u192 d=add(from_u64(square_delta((int64_t)px-x0)),from_u64(square_delta((int64_t)py-y0)));
    return cmp(d,from_u64(r2))<=0;
}

bool geomaris_capsule_contains2_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by,
                              int32_t px,int32_t py,uint32_t radius)
{
    int64_t dx=(int64_t)bx-ax,dy=(int64_t)by-ay;
    int64_t wx=(int64_t)px-ax,wy=(int64_t)py-ay;
    u192 len2=add(from_u64(square_delta(dx)),from_u64(square_delta(dy)));
    u192 r2=from_u64((uint64_t)radius*radius);
    s192 dot=signed_sum(product(wx,dx),product(wy,dy));
    if(cmp(len2,from_u64(0u))==0||dot.sign<=0)return within_endpoint(ax,ay,px,py,(uint64_t)radius*radius);
    if(cmp(dot.mag,len2)>=0)return within_endpoint(bx,by,px,py,(uint64_t)radius*radius);
    {
        s192 second=product(dy,wx);second.sign=-second.sign;
        s192 cross=signed_sum(product(dx,wy),second);
        u192 lhs=mul65(cross.mag,cross.mag),rhs=mul65(r2,len2);
        return cmp(lhs,rhs)<=0;
    }
}
