#include <geomaris/geomaris_quat_to_euler_q.h>
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t q[4];while(scanf("%d%d%d%d",&q[0],&q[1],&q[2],&q[3])==4){int32_t e[3]={123,456,789};int ok=geomaris_quat_to_euler_q(q,e);printf("%d %d %d %d\n",ok,e[0],e[1],e[2]);}return 0;}
