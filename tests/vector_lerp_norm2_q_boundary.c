#include <stdint.h>
#include <stdio.h>
#include "geomaris/geomaris_vector_lerp_norm2_q.h"
int main(void){int16_t a[2]={32767,0},b[2]={0,32767},o[2]={11,22};if(!geomaris_vector_lerp_norm2_q(a,b,0,o)||o[0]!=32767||o[1]!=0)return 1;if(!geomaris_vector_lerp_norm2_q(a,b,65536,o)||o[0]!=0||o[1]!=32767)return 2;o[0]=11;o[1]=22;if(geomaris_vector_lerp_norm2_q(a,b,65537,o)||o[0]!=11||o[1]!=22)return 3;b[0]=-32767;b[1]=0;if(geomaris_vector_lerp_norm2_q(a,b,32768,o)||o[0]!=11||o[1]!=22)return 4;if(geomaris_vector_lerp_norm2_q(0,b,0,o)||geomaris_vector_lerp_norm2_q(a,0,0,o)||geomaris_vector_lerp_norm2_q(a,b,0,0))return 5;puts("boundary and atomic-failure checks PASS");return 0;}
