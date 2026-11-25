#include "geomaris/geomaris_heading_pitch_from_vec3_q.h"
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t v[3];while(scanf("%d%d%d",&v[0],&v[1],&v[2])==3){uint32_t h=123;int32_t p=456;int ok=geomaris_heading_pitch_from_vec3_q(v,&h,&p);printf("%d %u %d\n",ok,h,p);}return 0;}
