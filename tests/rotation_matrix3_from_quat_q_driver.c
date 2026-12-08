#include <geomaris/geomaris_rotation_matrix3_from_quat_q.h>
#include <inttypes.h>
#include <stdio.h>
int main(void){int32_t q[4];while(scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32,&q[0],&q[1],&q[2],&q[3])==4){geomaris_matrix3_q m;if(!geomaris_rotation_matrix3_from_quat_q(q,&m))return 2;for(unsigned i=0;i<9;i++)printf("%s%d",i?" ":"",m.element[i]);puts("");}return 0;}
