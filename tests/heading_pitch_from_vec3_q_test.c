#include <geomaris/geomaris_heading_pitch_from_vec3_q.h>
#include <stddef.h>
#include <stdint.h>
#define ONE INT32_C(1073741824)
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
int main(void){int32_t v[3]={ONE,0,0},p=11;uint32_t h=22,s=1384u;
 CHECK(!geomaris_heading_pitch_from_vec3_q(NULL,&h,&p));CHECK(!geomaris_heading_pitch_from_vec3_q(v,NULL,&p));CHECK(!geomaris_heading_pitch_from_vec3_q(v,&h,NULL));
 CHECK(geomaris_heading_pitch_from_vec3_q(v,&h,&p)&&h==0&&p==0);
  v[0]=0;v[1]=ONE;CHECK(geomaris_heading_pitch_from_vec3_q(v,&h,&p)&&h>=UINT32_C(0x40000000)-4u&&h<=UINT32_C(0x40000000)+4u&&p==0);
 v[1]=0;v[2]=ONE;CHECK(geomaris_heading_pitch_from_vec3_q(v,&h,&p)&&h==0&&p==INT32_C(1073741824));
 v[2]=-ONE;CHECK(geomaris_heading_pitch_from_vec3_q(v,&h,&p)&&h==0&&p==-INT32_C(1073741824));
 v[0]=v[1]=v[2]=0;h=22;p=11;CHECK(!geomaris_heading_pitch_from_vec3_q(v,&h,&p)&&h==22&&p==11);
 v[0]=ONE+1;CHECK(!geomaris_heading_pitch_from_vec3_q(v,&h,&p)&&h==22&&p==11);
 for(unsigned i=0;i<10000;i++){for(unsigned j=0;j<3;j++){s=s*1664525u+1013904223u;v[j]=(int32_t)((int64_t)(s%2147483649u)-ONE);}if(!(v[0]|v[1]|v[2]))v[0]=1;CHECK(geomaris_heading_pitch_from_vec3_q(v,&h,&p));CHECK(p>=-INT32_C(1073741824)&&p<=INT32_C(1073741824));}
 return 0;}
