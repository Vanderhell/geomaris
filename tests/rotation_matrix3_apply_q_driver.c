#include <geomaris/geomaris_rotation_matrix3_apply_q.h>
#include <inttypes.h>
#include <stdio.h>
int main(void){geomaris_matrix3_q m;int32_t v[3];while(scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32,&m.element[0],&m.element[1],&m.element[2],&m.element[3],&m.element[4],&m.element[5],&m.element[6],&m.element[7],&m.element[8],&v[0],&v[1],&v[2])==12){int32_t o[3];if(geomaris_rotation_matrix3_apply_q(&m,v,o))printf("1 %" PRId32 " %" PRId32 " %" PRId32 "\n",o[0],o[1],o[2]);else puts("0");}return 0;}
