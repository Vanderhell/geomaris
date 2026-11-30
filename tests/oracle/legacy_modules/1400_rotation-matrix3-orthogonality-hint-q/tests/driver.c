#include "../include/pc_rotation_matrix3_orthogonality_hint_q.h"
#include <inttypes.h>
#include <stdio.h>
int main(void){pc_matrix3_q m;while(scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNd32,&m.element[0],&m.element[1],&m.element[2],&m.element[3],&m.element[4],&m.element[5],&m.element[6],&m.element[7],&m.element[8])==9){uint64_t e;if(!pc_rotation_matrix3_orthogonality_hint_q(&m,&e))puts("0");else printf("1 %" PRIu64 "\n",e);}return 0;}