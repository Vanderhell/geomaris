#include <geomaris/geomaris_quat_from_euler_q.h>
#include <stddef.h>
#include <stdint.h>
#define ONE INT32_C(1073741824)
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
int main(void){int32_t q[4]={9,8,7,6};uint32_t s=1376u;CHECK(!geomaris_quat_from_euler_q(0,0,0,NULL));CHECK(geomaris_quat_from_euler_q(0,0,0,q));CHECK(q[0]==ONE&&q[1]==0&&q[2]==0&&q[3]==0);CHECK(geomaris_quat_from_euler_q(0,0,UINT32_C(0x80000000),q));CHECK(q[0]>=-4&&q[0]<=4&&q[1]==0&&q[2]==0&&q[3]==ONE);CHECK(geomaris_quat_from_euler_q(UINT32_C(0x80000000),0,0,q));CHECK(q[0]>=-4&&q[0]<=4&&q[1]==ONE&&q[2]==0&&q[3]==0);for(unsigned i=0;i<10000;i++){uint32_t r,p,y;uint64_t n=0;s=s*1664525u+1013904223u;r=s;s=s*1664525u+1013904223u;p=s;s=s*1664525u+1013904223u;y=s;CHECK(geomaris_quat_from_euler_q(r,p,y,q));for(unsigned j=0;j<4;j++){int64_t x=q[j];n+=(uint64_t)(x*x);}CHECK(n>=(UINT64_C(1)<<60)-(UINT64_C(1)<<35)&&n<=(UINT64_C(1)<<60)+(UINT64_C(1)<<35));}return 0;}
