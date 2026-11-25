#include "geomaris/geomaris_coplanar4_i32.h"
typedef struct { uint32_t v[3]; } u96;
typedef struct { u96 m; int s; } s96;
typedef struct { uint32_t v[4]; } u128;
typedef struct { u128 m; int s; } s128;
typedef struct { uint32_t m; int s; } delta;
static delta dif(int32_t a,int32_t b){int64_t d=(int64_t)a-b;delta r;r.s=(d>0)-(d<0);r.m=(uint32_t)(d<0?-d:d);return r;}
static u96 from64(uint64_t x){u96 r={{(uint32_t)x,(uint32_t)(x>>32),0u}};return r;}
static int cmp96(u96 a,u96 b){int i;for(i=2;i>=0;--i)if(a.v[i]!=b.v[i])return a.v[i]>b.v[i]?1:-1;return 0;}
static u96 add96(u96 a,u96 b){u96 r;uint64_t c=0;unsigned i;for(i=0;i<3;++i){uint64_t t=(uint64_t)a.v[i]+b.v[i]+c;r.v[i]=(uint32_t)t;c=t>>32;}return r;}
static u96 sub96(u96 a,u96 b){u96 r;uint64_t q=0;unsigned i;for(i=0;i<3;++i){uint64_t t=(uint64_t)b.v[i]+q,x=a.v[i];r.v[i]=(uint32_t)(x-t);q=x<t;}return r;}
static s96 sadd(s96 a,s96 b){s96 r;int c;if(!a.s)return b;if(!b.s)return a;if(a.s==b.s){r.m=add96(a.m,b.m);r.s=a.s;return r;}c=cmp96(a.m,b.m);if(!c){r.m=from64(0);r.s=0;}else if(c>0){r.m=sub96(a.m,b.m);r.s=a.s;}else{r.m=sub96(b.m,a.m);r.s=b.s;}return r;}
static s96 cross(delta a,delta b,delta c,delta d){s96 x,y;x.m=from64((uint64_t)a.m*b.m);x.s=a.s*b.s;y.m=from64((uint64_t)c.m*d.m);y.s=-c.s*d.s;return sadd(x,y);}
static u128 mul96x32(u96 a,uint32_t b){u128 r={{0u,0u,0u,0u}};uint64_t c=0;unsigned i;for(i=0;i<3;++i){uint64_t t=(uint64_t)a.v[i]*b+c;r.v[i]=(uint32_t)t;c=t>>32;}r.v[3]=(uint32_t)c;return r;}
static int cmp128(u128 a,u128 b){int i;for(i=3;i>=0;--i)if(a.v[i]!=b.v[i])return a.v[i]>b.v[i]?1:-1;return 0;}
static u128 add128(u128 a,u128 b){u128 r;uint64_t c=0;unsigned i;for(i=0;i<4;++i){uint64_t t=(uint64_t)a.v[i]+b.v[i]+c;r.v[i]=(uint32_t)t;c=t>>32;}return r;}
static u128 sub128(u128 a,u128 b){u128 r;uint64_t q=0;unsigned i;for(i=0;i<4;++i){uint64_t t=(uint64_t)b.v[i]+q,x=a.v[i];r.v[i]=(uint32_t)(x-t);q=x<t;}return r;}
static s128 term(s96 a,delta b){s128 r;r.m=mul96x32(a.m,b.m);r.s=a.s*b.s;return r;}
static s128 sum128(s128 a,s128 b){s128 r;int c;if(!a.s)return b;if(!b.s)return a;if(a.s==b.s){r.m=add128(a.m,b.m);r.s=a.s;return r;}c=cmp128(a.m,b.m);if(!c){r.m.v[0]=r.m.v[1]=r.m.v[2]=r.m.v[3]=0;r.s=0;}else if(c>0){r.m=sub128(a.m,b.m);r.s=a.s;}else{r.m=sub128(b.m,a.m);r.s=b.s;}return r;}
bool geomaris_coplanar4_i32(int32_t ax,int32_t ay,int32_t az,int32_t bx,int32_t by,int32_t bz,int32_t cx,int32_t cy,int32_t cz,int32_t dx,int32_t dy,int32_t dz){
 delta abx=dif(bx,ax),aby=dif(by,ay),abz=dif(bz,az),acx=dif(cx,ax),acy=dif(cy,ay),acz=dif(cz,az),adx=dif(dx,ax),ady=dif(dy,ay),adz=dif(dz,az);
 s96 nx=cross(aby,acz,abz,acy),ny=cross(abz,acx,abx,acz),nz=cross(abx,acy,aby,acx);
 s128 v=term(nx,adx);v=sum128(v,term(ny,ady));v=sum128(v,term(nz,adz));return v.s==0;
}

