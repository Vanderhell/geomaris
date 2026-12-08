#include <geomaris/geomaris_quat_integrate_gyro_q.h>
#include <stddef.h>
#include <stdint.h>
#define ONE INT32_C(1073741824)
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
int main(void){int32_t q[4]={ONE,0,0,0},g[3]={0,0,65536},o[4]={1,2,3,4};uint32_t s=1378u;
 CHECK(!geomaris_quat_integrate_gyro_q(NULL,g,1000,o));CHECK(!geomaris_quat_integrate_gyro_q(q,NULL,1000,o));CHECK(!geomaris_quat_integrate_gyro_q(q,g,100001,o));
 g[0]=INT32_C(65536001);CHECK(!geomaris_quat_integrate_gyro_q(q,g,1000,o));CHECK(o[0]==1&&o[1]==2&&o[2]==3&&o[3]==4);g[0]=0;
 {int32_t zero[4]={0,0,0,0};CHECK(!geomaris_quat_integrate_gyro_q(zero,g,1000,o));CHECK(o[0]==1&&o[1]==2&&o[2]==3&&o[3]==4);}
 CHECK(geomaris_quat_integrate_gyro_q(q,g,0,o));CHECK(o[0]==ONE&&o[1]==0&&o[2]==0&&o[3]==0);
  CHECK(geomaris_quat_integrate_gyro_q(q,g,1000,o));CHECK(o[0]>ONE-1000&&o[0]<=ONE&&o[3]>0);
 for(unsigned i=0;i<10000;i++){for(unsigned j=0;j<4;j++){s=s*1664525u+1013904223u;q[j]=(int32_t)s;}if(!(q[0]|q[1]|q[2]|q[3]))q[0]=1;for(unsigned j=0;j<3;j++){s=s*1664525u+1013904223u;g[j]=(int32_t)((int64_t)(s%131072001u)-65536000);}CHECK(geomaris_quat_integrate_gyro_q(q,g,s%100001u,o));}
 return 0;}
