#include "geomaris/geomaris_quat_to_euler_q.h"
#include "geomaris_internal/quat_normalize_q.h"
#include <limits.h>
#include <stddef.h>

#define ONE INT32_C(1073741824)
#define QUARTER INT64_C(1073741824)
#define HALF INT64_C(2147483648)
static const int64_t at[31]={536870912,316933406,167458907,85004756,42667331,21354465,10679838,5340245,2670163,1335087,667544,333772,166886,83443,41722,20861,10430,5215,2608,1304,652,326,163,81,41,20,10,5,3,1,1};
static int64_t shr(int64_t x,unsigned n){uint64_t m=x<0?(uint64_t)(-x):(uint64_t)x;int64_t q=(int64_t)(m>>n);return x<0?-q:q;}
static int64_t atan2_turn(int64_t x,int64_t y){int64_t z=0;if(x==0)return y>0?QUARTER:(y<0?-QUARTER:0);if(x<0){if(y>=0)z=HALF;else z=-HALF;x=-x;y=-y;}if(y==0)return z;if(x>0){uint64_t ay=(uint64_t)(y<0?-y:y);if(ay*1024u<=(uint64_t)x){uint64_t p=ay*UINT64_C(683565276);int64_t a=(int64_t)((p+(uint64_t)x/2u)/(uint64_t)x);return z+(y<0?-a:a);}}x*=INT64_C(1073741824);y*=INT64_C(1073741824);for(unsigned i=0;i<31;i++){int64_t sx=shr(x,i),sy=shr(y,i);if(y>0){x+=sy;y-=sx;z+=at[i];}else if(y<0){x-=sy;y+=sx;z-=at[i];}}return z;}
static int32_t signed_phase(int64_t x){while(x>=HALF)x-=INT64_C(4294967296);while(x< -HALF)x+=INT64_C(4294967296);return (int32_t)x;}
static uint64_t sqrt_floor(uint64_t n){uint64_t lo=0,hi=UINT64_C(1073741825);while(lo+1<hi){uint64_t m=lo+(hi-lo)/2;if(m*m<=n)lo=m;else hi=m;}return lo;}
static int64_t round30(int64_t x){uint64_t m=x<0?(uint64_t)(-x):(uint64_t)x,q=m>>30,r=m&((UINT64_C(1)<<30)-1u);if(r>(UINT64_C(1)<<29)||(r==(UINT64_C(1)<<29)&&(q&1u)))q++;return x<0?-(int64_t)q:(int64_t)q;}
bool geomaris_quat_to_euler_q(const int32_t input[4],int32_t out[3]){int32_t q[4],r[3];int64_t w,x,y,z,sinp,roll_y,roll_x,yaw_y,yaw_x;int64_t pitch;uint64_t c2,root;if(input==NULL||out==NULL||!geomaris_quat_normalize_q(input,q))return false;w=q[0];x=q[1];y=q[2];z=q[3];
 roll_y=round30(2*(w*x+y*z));roll_x=ONE-round30(2*(x*x+y*y));yaw_y=round30(2*(w*z+x*y));yaw_x=ONE-round30(2*(y*y+z*z));sinp=round30(2*(w*y-z*x));if(sinp>ONE)sinp=ONE;if(sinp< -ONE)sinp=-ONE;
 if(sinp>=ONE-4||sinp<=-ONE+4){
  r[0]=0;pitch=sinp<0?-QUARTER:QUARTER;pitch=signed_phase(pitch);r[2]=signed_phase(2*atan2_turn(w,z));r[1]=(int32_t)pitch;
 }else{
  c2=(uint64_t)(ONE*(int64_t)ONE-sinp*sinp);root=sqrt_floor(c2);if(c2-root*root>root)root++;
  pitch=atan2_turn((int64_t)root,sinp);r[0]=signed_phase(atan2_turn(roll_x,roll_y));r[2]=signed_phase(atan2_turn(yaw_x,yaw_y));r[1]=signed_phase(pitch);
 }
 for(unsigned i=0;i<3;i++)out[i]=r[i];
 return true;
}
