#include <geomaris/geomaris_quat_integrate_gyro_q.h>
#include <stdint.h>
#include <stdio.h>
#define ONE INT32_C(1073741824)
int main(void){int32_t q[4]={ONE,0,0,0},g[3]={0,0,65536};for(unsigned i=0;i<100000;i++)if(!geomaris_quat_integrate_gyro_q(q,g,1000,q))return 1;int64_t dw=(int64_t)q[0]-INT64_C(1036124384),dz=(int64_t)q[3]-INT64_C(-281722854);if(dw<0)dw=-dw;if(dz<0)dz=-dz;printf("100k updates final q=(%ld,%ld,%ld,%ld), errors=(%lld,%lld) codes\n",q[0],q[1],q[2],q[3],(long long)dw,(long long)dz);if(dw>300000||dz>300000)return 2;return 0;}
