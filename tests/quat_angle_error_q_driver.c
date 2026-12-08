#include <geomaris/geomaris_quat_angle_error_q.h>
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t a[4],b[4];while(scanf("%d%d%d%d%d%d%d%d",&a[0],&a[1],&a[2],&a[3],&b[0],&b[1],&b[2],&b[3])==8){uint32_t o=123u;int ok=geomaris_quat_angle_error_q(a,b,&o);printf("%d %u\n",ok,o);}return 0;}
