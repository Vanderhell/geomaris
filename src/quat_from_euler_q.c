#include "geomaris/geomaris_quat_from_euler_q.h"
#include "geomaris_internal/geomaris_quat_from_axis_angle_q.h"
#include "geomaris_internal/geomaris_quat_mul_q.h"
#include "geomaris_internal/quat_normalize_q.h"

#define ONE INT32_C(1073741824)
bool geomaris_quat_from_euler_q(uint32_t roll,uint32_t pitch,uint32_t yaw,int32_t output[4]){
    const int32_t ax[3]={ONE,0,0},ay[3]={0,ONE,0},az[3]={0,0,ONE};
    int32_t qx[4],qy[4],qz[4],zy[4],zyx[4],result[4];
    if(output==0)return false;
    if(!geomaris_quat_from_axis_angle_q(ax,roll,qx)||!geomaris_quat_from_axis_angle_q(ay,pitch,qy)||
       !geomaris_quat_from_axis_angle_q(az,yaw,qz)||!geomaris_quat_mul_q(qz,qy,zy)||
       !geomaris_quat_mul_q(zy,qx,zyx)||!geomaris_quat_normalize_q(zyx,result))return false;
    for(unsigned i=0;i<4;i++)output[i]=result[i];
    return true;
}
