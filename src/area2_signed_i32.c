#include "geomaris/geomaris_area2_signed_i32.h"
typedef struct { uint64_t mag; int sign; } signed_product;
static uint64_t magnitude_i64(int64_t v){return v<0?(uint64_t)(-v):(uint64_t)v;}
static signed_product product(int64_t a,int64_t b){signed_product r;r.mag=magnitude_i64(a)*magnitude_i64(b);r.sign=((a>0)-(a<0))*((b>0)-(b<0));if(r.mag==0u)r.sign=0;return r;}
bool geomaris_area2_signed_i32(int32_t ax,int32_t ay,int32_t bx,int32_t by,int32_t cx,int32_t cy,geomaris_signed_area2_i32 *area){
 int64_t abx=(int64_t)bx-ax,aby=(int64_t)by-ay,acx=(int64_t)cx-ax,acy=(int64_t)cy-ay;
 signed_product p=product(abx,acy),q=product(aby,acx);geomaris_signed_area2_i32 r;
 if(p.sign==0){r.sign=(int8_t)-q.sign;r.magnitude=q.mag;}
 else if(q.sign==0){r.sign=(int8_t)p.sign;r.magnitude=p.mag;}
 else if(p.sign!=q.sign){r.sign=(int8_t)p.sign;r.magnitude=p.mag+q.mag;}
 else if(p.mag>q.mag){r.sign=(int8_t)p.sign;r.magnitude=p.mag-q.mag;}
 else if(q.mag>p.mag){r.sign=(int8_t)-p.sign;r.magnitude=q.mag-p.mag;}
 else {r.sign=0;r.magnitude=0u;}
 if(area==0){return false;}
 *area=r;
 return true;
}
