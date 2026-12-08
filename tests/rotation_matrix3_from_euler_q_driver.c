#include <geomaris/geomaris_rotation_matrix3_from_euler_q.h>
#include <inttypes.h>
#include <stdio.h>
int main(void){uint32_t a,b,c;while(scanf("%" SCNu32 " %" SCNu32 " %" SCNu32,&a,&b,&c)==3){int32_t m[9];if(!geomaris_rotation_matrix3_from_euler_q(a,b,c,m))return 2;for(unsigned i=0;i<9;i++)printf("%s%d",i?" ":"",m[i]);puts("");}return 0;}
