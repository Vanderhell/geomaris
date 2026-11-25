#include "geomaris/geomaris_rotation_matrix3_from_euler_q.h"
#include "geomaris/geomaris_quat_from_euler_q.h"
#include <stddef.h>
#include <stdint.h>
#define ONE INT32_C(1073741824)
static int64_t rne30(int64_t x){uint64_t m=x<0?(uint64_t)(-x):(uint64_t)x,q=m>>30,r=m&((UINT64_C(1)<<30)-1u);if(r>(UINT64_C(1)<<29)||(r==(UINT64_C(1)<<29)&&(q&1u)))++q;return x<0?-(int64_t)q:(int64_t)q;}
static int32_t clamp30(int64_t x){return x>ONE?ONE:(x< -ONE?-ONE:(int32_t)x);}
bool geomaris_rotation_matrix3_from_euler_q(uint32_t roll,uint32_t pitch,uint32_t yaw,int32_t out[9]){int32_t q[4],m[9];int64_t w,x,y,z;if(out==NULL||!geomaris_quat_from_euler_q(roll,pitch,yaw,q))return false;w=q[0];x=q[1];y=q[2];z=q[3];
 m[0]=clamp30(rne30((w*w+x*x)-(y*y+z*z)));m[1]=clamp30(rne30(2*(x*y-w*z)));m[2]=clamp30(rne30(2*(x*z+w*y)));
 m[3]=clamp30(rne30(2*(x*y+w*z)));m[4]=clamp30(rne30((w*w-x*x)+(y*y-z*z)));m[5]=clamp30(rne30(2*(y*z-w*x)));
 m[6]=clamp30(rne30(2*(x*z-w*y)));m[7]=clamp30(rne30(2*(y*z+w*x)));m[8]=clamp30(rne30((w*w-x*x)-(y*y-z*z)));
 for(unsigned i=0;i<9;i++){out[i]=m[i];}
 return true;}
