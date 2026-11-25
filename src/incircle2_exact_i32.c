#include "geomaris/geomaris_incircle2_exact_i32.h"
#include "geomaris_internal/orient2_exact_i32.h"
#include <stddef.h>

typedef struct { uint32_t v[3]; } u96;
typedef struct { u96 mag; int sign; } s96;
typedef struct { uint32_t v[6]; } u192;
typedef struct { u192 mag; int sign; } s192;
typedef struct { uint64_t mag; int sign; } sdelta;

static sdelta delta_i32(int32_t a,int32_t b)
{
    const int64_t d=(int64_t)a-(int64_t)b;
    sdelta r;
    r.sign=(d>0)-(d<0);
    r.mag=d<0?(uint64_t)(-d):(uint64_t)d;
    return r;
}

static u96 from_u64(uint64_t x)
{
    u96 r={{(uint32_t)x,(uint32_t)(x>>32),0u}};
    return r;
}

static u96 u96_add(u96 a,u96 b)
{
    u96 r; uint64_t carry=0u; unsigned i;
    for(i=0u;i<3u;++i){const uint64_t s=(uint64_t)a.v[i]+b.v[i]+carry;r.v[i]=(uint32_t)s;carry=s>>32;}
    return r;
}

static int u96_cmp(u96 a,u96 b)
{
    unsigned i=3u;
    while(i>0u){--i;if(a.v[i]!=b.v[i])return a.v[i]>b.v[i]?1:-1;}
    return 0;
}

static u96 u96_sub(u96 a,u96 b)
{
    u96 r; uint64_t borrow=0u; unsigned i;
    for(i=0u;i<3u;++i){const uint64_t sub=(uint64_t)b.v[i]+borrow;const uint64_t av=a.v[i];r.v[i]=(uint32_t)(av-sub);borrow=av<sub;}
    return r;
}

static s96 signed_product(sdelta a,sdelta b,int negate)
{
    s96 r;
    r.mag=from_u64(a.mag*b.mag);
    r.sign=a.sign*b.sign*(negate?-1:1);
    return r;
}

static s96 s96_add(s96 a,s96 b)
{
    s96 r; int cmp;
    if(a.sign==0)return b;
    if(b.sign==0)return a;
    if(a.sign==b.sign){r.mag=u96_add(a.mag,b.mag);r.sign=a.sign;return r;}
    cmp=u96_cmp(a.mag,b.mag);
    if(cmp==0){r.mag=from_u64(0u);r.sign=0;}
    else if(cmp>0){r.mag=u96_sub(a.mag,b.mag);r.sign=a.sign;}
    else {r.mag=u96_sub(b.mag,a.mag);r.sign=b.sign;}
    return r;
}

static s96 cross(sdelta ax,sdelta ay,sdelta bx,sdelta by)
{
    return s96_add(signed_product(ax,by,0),signed_product(bx,ay,1));
}

static u96 lift(sdelta x,sdelta y)
{
    const uint64_t xx=x.mag*x.mag,yy=y.mag*y.mag;
    return u96_add(from_u64(xx),from_u64(yy));
}

static u192 u96_mul(u96 a,u96 b)
{
    u192 r={{0u,0u,0u,0u,0u,0u}}; unsigned i,j;
    for(i=0u;i<3u;++i){
        uint64_t carry=0u;
        for(j=0u;j<3u;++j){
            const unsigned k=i+j;
            const uint64_t cur=(uint64_t)a.v[i]*b.v[j]+r.v[k]+carry;
            r.v[k]=(uint32_t)cur;carry=cur>>32;
        }
        {unsigned k=i+3u;while(carry!=0u&&k<6u){const uint64_t cur=(uint64_t)r.v[k]+carry;r.v[k]=(uint32_t)cur;carry=cur>>32;++k;}}
    }
    return r;
}

static int u192_cmp(u192 a,u192 b)
{
    unsigned i=6u;while(i>0u){--i;if(a.v[i]!=b.v[i])return a.v[i]>b.v[i]?1:-1;}return 0;
}

static u192 u192_add(u192 a,u192 b)
{
    u192 r;uint64_t carry=0u;unsigned i;
    for(i=0u;i<6u;++i){const uint64_t s=(uint64_t)a.v[i]+b.v[i]+carry;r.v[i]=(uint32_t)s;carry=s>>32;}
    return r;
}

static u192 u192_sub(u192 a,u192 b)
{
    u192 r;uint64_t borrow=0u;unsigned i;
    for(i=0u;i<6u;++i){const uint64_t sub=(uint64_t)b.v[i]+borrow;const uint64_t av=a.v[i];r.v[i]=(uint32_t)(av-sub);borrow=av<sub;}
    return r;
}

static s192 term(u96 positive,s96 signed_value)
{
    s192 r;
    if(signed_value.sign==0 ||
       (positive.v[0]==0u && positive.v[1]==0u && positive.v[2]==0u) ||
       (signed_value.mag.v[0]==0u && signed_value.mag.v[1]==0u && signed_value.mag.v[2]==0u)){
        unsigned i;for(i=0u;i<6u;++i)r.mag.v[i]=0u;r.sign=0;
    }
    else {r.mag=u96_mul(positive,signed_value.mag);r.sign=signed_value.sign;}
    return r;
}

static s192 s192_add(s192 a,s192 b)
{
    s192 r;int cmp;
    if(a.sign==0)return b;
    if(b.sign==0)return a;
    if(a.sign==b.sign){r.mag=u192_add(a.mag,b.mag);r.sign=a.sign;return r;}
    cmp=u192_cmp(a.mag,b.mag);
    if(cmp==0){unsigned i;for(i=0u;i<6u;++i)r.mag.v[i]=0u;r.sign=0;}
    else if(cmp>0){r.mag=u192_sub(a.mag,b.mag);r.sign=a.sign;}
    else {r.mag=u192_sub(b.mag,a.mag);r.sign=b.sign;}
    return r;
}

bool geomaris_incircle2_exact_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by,
                            int32_t cx,int32_t cy,int32_t dx,int32_t dy,
                            int8_t *position)
{
    sdelta adx,ady,bdx,bdy,cdx,cdy;
    u96 al,bl,cl;
    s96 bc,ca,ab;
    s192 sum,t;
    if(position==NULL||geomaris_orient2_exact_i32(ax,ay,bx,by,cx,cy)==0)return false;
    adx=delta_i32(ax,dx);ady=delta_i32(ay,dy);
    bdx=delta_i32(bx,dx);bdy=delta_i32(by,dy);
    cdx=delta_i32(cx,dx);cdy=delta_i32(cy,dy);
    al=lift(adx,ady);bl=lift(bdx,bdy);cl=lift(cdx,cdy);
    bc=cross(bdx,bdy,cdx,cdy);
    ca=cross(cdx,cdy,adx,ady);
    ab=cross(adx,ady,bdx,bdy);
    sum=term(al,bc);
    t=term(bl,ca);sum=s192_add(sum,t);
    t=term(cl,ab);sum=s192_add(sum,t);
    *position=(int8_t)sum.sign;
    return true;
}
