#include "geomaris/geomaris_quat_integrate_gyro_q.h"
#include "geomaris_internal/quat_normalize_q.h"
#include "geomaris_internal/q_hypot3.h"
#include "geomaris_internal/geomaris_quat_from_axis_angle_q.h"
#include "geomaris_internal/geomaris_quat_mul_q.h"
#include <stddef.h>

#define MAX_RATE INT32_C(65536000)
static uint64_t round_div_even(uint64_t n,uint64_t d){uint64_t q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return q;}
static uint32_t rate_dt_to_phase(uint64_t rate,uint32_t dt){
 const uint64_t den=UINT64_C(1000000000000),coef=UINT64_C(10430378350);
 uint64_t p=rate*dt,q=p/den,r=p%den,a=r/UINT64_C(1000000),b=r%UINT64_C(1000000);
 uint64_t ac=a*coef,tail=(ac%UINT64_C(1000000))*UINT64_C(1000000)+b*coef;
 uint64_t phase=q*coef+ac/UINT64_C(1000000)+round_div_even(tail,den);
 return (uint32_t)phase;
}
bool geomaris_quat_integrate_gyro_q(const int32_t orientation[4],const int32_t gyro[3],uint32_t dt,int32_t output[4]){
 int32_t q[4],delta[4],product[4],result[4],magnitude;bool stationary=true;
 if(orientation==NULL||gyro==NULL||output==NULL||dt>100000u)return false;
 for(unsigned i=0;i<3;i++){if(gyro[i]<-MAX_RATE||gyro[i]>MAX_RATE)return false;if(gyro[i]!=0)stationary=false;}
 if(!geomaris_quat_normalize_q(orientation,q))return false;
 if(dt==0u||stationary){for(unsigned i=0;i<4;i++)output[i]=q[i];return true;}
 if(!geomaris_q_hypot3(gyro[0],gyro[1],gyro[2],&magnitude))return false;
 if(!geomaris_quat_from_axis_angle_q(gyro,rate_dt_to_phase((uint32_t)magnitude,dt),delta)||
    !geomaris_quat_mul_q(q,delta,product)||!geomaris_quat_normalize_q(product,result))return false;
 for(unsigned i=0;i<4;i++)output[i]=result[i];
 return true;
}
