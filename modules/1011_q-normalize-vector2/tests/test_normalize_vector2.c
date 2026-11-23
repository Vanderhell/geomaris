#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <limits.h>
#include "pc_normalize_vector2.h"
static int check(int32_t x,int32_t y){int32_t qx=99,qy=98;if(x==0&&y==0)return !(!pc_q_normalize_vector2_experiment(x,y,&qx,&qy)&&qx==99&&qy==98);if(!pc_q_normalize_vector2_experiment(x,y,&qx,&qy))return 2;long double n=sqrtl((long double)x*x+(long double)y*y);long double ex=(long double)x*32768.0L/n,ey=(long double)y*32768.0L/n;if(fabsl((long double)qx-ex)>0.501L||fabsl((long double)qy-ey)>0.501L)return 3;long double unit=sqrtl((long double)qx*qx+(long double)qy*qy)/32768.0L;if(fabsl(unit-1.0L)>0.0001L)return 4;return 0;}
int main(void){for(int x=-128;x<128;x++)for(int y=-128;y<128;y++)if(check(x,y))return 1;const int32_t e[]={INT32_MIN,INT32_MIN+1,-1,0,1,INT32_MAX-1,INT32_MAX};for(unsigned i=0;i<7;i++)for(unsigned j=0;j<7;j++)if(check(e[i],e[j]))return 2;uint32_t s=0x4d21b973u;for(unsigned k=0;k<100000;k++){s^=s<<13;s^=s>>17;s^=s<<5;int32_t x=(int32_t)((int64_t)s-INT64_C(2147483648));s^=s<<13;s^=s>>17;s^=s<<5;int32_t y=(int32_t)((int64_t)s-INT64_C(2147483648));if(check(x,y))return 3;}int32_t a=1,b=2;if(pc_q_normalize_vector2_experiment(0,0,&a,&b)||a!=1||b!=2)return 4;if(pc_q_normalize_vector2_experiment(1,2,NULL,&b)||b!=2)return 5;if(pc_q_normalize_vector2_experiment(1,2,&a,NULL)||a!=1)return 6;a=17;if(pc_q_normalize_vector2_experiment(1,2,&a,&a)||a!=17)return 7;puts("PASS: 65536 exhaustive + 49 endpoint pairs + 100000 seeded + invalid/alias transaction; error<=0.501 Q15 raw");return 0;}
