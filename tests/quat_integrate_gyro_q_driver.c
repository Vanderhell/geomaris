#include "geomaris/geomaris_quat_integrate_gyro_q.h"
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t q[4],g[3];uint32_t dt;while(scanf("%d%d%d%d%d%d%d%u",&q[0],&q[1],&q[2],&q[3],&g[0],&g[1],&g[2],&dt)==8){int32_t o[4]={123,456,789,10};int ok=geomaris_quat_integrate_gyro_q(q,g,dt,o);printf("%d %d %d %d %d\n",ok,o[0],o[1],o[2],o[3]);}return 0;}
