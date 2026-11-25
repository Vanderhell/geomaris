#include "geomaris/geomaris_quat_to_euler_q.h"
#include <stddef.h>
#include <stdint.h>
#define ONE INT32_C(1073741824)
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
int main(void){int32_t q[4]={ONE,0,0,0},e[3]={7,8,9};uint32_t s=1377u;
 CHECK(!geomaris_quat_to_euler_q(NULL,e));CHECK(!geomaris_quat_to_euler_q(q,NULL));
 CHECK(geomaris_quat_to_euler_q(q,e));CHECK(e[0]==0&&e[1]==0&&e[2]==0);
 q[0]=q[1]=q[2]=q[3]=0;CHECK(!geomaris_quat_to_euler_q(q,e));CHECK(e[0]==0&&e[1]==0&&e[2]==0);
 q[0]=759250125;q[1]=0;q[2]=759250125;q[3]=0;CHECK(geomaris_quat_to_euler_q(q,e));CHECK(e[0]==0&&e[1]==INT32_C(1073741824));
 for(unsigned i=0;i<10000;i++){for(unsigned j=0;j<4;j++){s=s*1664525u+1013904223u;q[j]=(int32_t)s;}if(!(q[0]|q[1]|q[2]|q[3]))q[0]=1;CHECK(geomaris_quat_to_euler_q(q,e));CHECK(e[1]>=-INT32_C(1073741824)&&e[1]<=INT32_C(1073741824));}
 return 0;}
