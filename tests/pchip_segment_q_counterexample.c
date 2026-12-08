#include <stdio.h>
#include <stdint.h>
#include <geomaris/geomaris_pchip_segment_q.h>
int main(void){int16_t out=0;geomaris_pchip_segment_q(-4688,13868,13698,8840,51978,&out);printf("%d\n",out);return 0;}
