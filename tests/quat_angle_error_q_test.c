#include <geomaris/geomaris_quat_angle_error_q.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#define ONE INT32_C(1073741824)
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
int main(void){int32_t a[4]={ONE,0,0,0},b[4]={ONE,0,0,0};uint32_t out=77u,s=1374u;
 CHECK(!geomaris_quat_angle_error_q(NULL,b,&out));CHECK(!geomaris_quat_angle_error_q(a,NULL,&out));CHECK(!geomaris_quat_angle_error_q(a,b,NULL));
 CHECK(geomaris_quat_angle_error_q(a,b,&out)&&out==0u);b[0]=-ONE;CHECK(geomaris_quat_angle_error_q(a,b,&out)&&out==0u);
 b[0]=0;b[1]=ONE;CHECK(geomaris_quat_angle_error_q(a,b,&out)&&out==UINT32_C(0x80000000));
 b[0]=b[1]=b[2]=b[3]=0;out=77u;CHECK(!geomaris_quat_angle_error_q(a,b,&out)&&out==77u);
 for(unsigned i=0;i<10000;i++){int32_t x[4],y[4],nx[4];uint32_t same,reverse;for(unsigned j=0;j<4;j++){s=s*1664525u+1013904223u;x[j]=(int32_t)s;if(x[j]==INT32_MIN)x[j]=INT32_MIN+1;s=s*1664525u+1013904223u;y[j]=(int32_t)s;}if(!(x[0]|x[1]|x[2]|x[3]))x[0]=1;if(!(y[0]|y[1]|y[2]|y[3]))y[0]=1;CHECK(geomaris_quat_angle_error_q(x,y,&out));CHECK(out<=UINT32_C(0x80000000));for(unsigned j=0;j<4;j++)nx[j]=-x[j];CHECK(geomaris_quat_angle_error_q(nx,y,&same));CHECK(geomaris_quat_angle_error_q(y,x,&reverse));if(same!=out||reverse!=out){fprintf(stderr,"i=%u out=%lu same=%lu reverse=%lu\n",i,(unsigned long)out,(unsigned long)same,(unsigned long)reverse);return __LINE__;}}
 return 0;}
