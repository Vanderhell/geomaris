#include <geomaris/geomaris_orientation_error_vec3_q.h>
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t c[4],t[4],o[3];while(scanf("%d%d%d%d%d%d%d%d",&c[0],&c[1],&c[2],&c[3],&t[0],&t[1],&t[2],&t[3])==8){int ok=geomaris_orientation_error_vec3_q(c,t,o);printf("%d %d %d %d\n",ok,o[0],o[1],o[2]);}return 0;}
