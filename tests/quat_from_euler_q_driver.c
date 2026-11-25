#include "geomaris/geomaris_quat_from_euler_q.h"
#include <stdint.h>
#include <stdio.h>
int main(void){uint32_t r,p,y;while(scanf("%u%u%u",&r,&p,&y)==3){int32_t q[4]={0};int ok=geomaris_quat_from_euler_q(r,p,y,q);printf("%d %d %d %d %d\n",ok,q[0],q[1],q[2],q[3]);}return 0;}
