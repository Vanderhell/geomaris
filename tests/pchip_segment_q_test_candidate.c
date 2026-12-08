#include <geomaris/geomaris_pchip_segment_q.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
static uint32_t s=867123;
static uint32_t rnd(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static long double mt(int64_t a,int64_t b){if(!a||!b||((a<0)!=(b<0)))return 0;return nearbyintl((long double)2*a*b/(a+b));}
static long double ideal(int16_t a,int16_t b,int16_t c,int16_t d,uint32_t ti){long double x=(long double)ti/65536.0L,m1=mt((int64_t)b-a,(int64_t)c-b),m2=mt((int64_t)c-b,(int64_t)d-c);return (2*x*x*x-3*x*x+1)*b+(-2*x*x*x+3*x*x)*c+(x*x*x-2*x*x+x)*m1+(x*x*x-x*x)*m2;}
int main(void){int n=0,maxerr=0,nonmono=0,outside=0;int16_t out;
#ifdef GEOMARIS_EMBEDDED_TEST
 const int curve_count=8,random_count=10000;
#else
 const int curve_count=160,random_count=200000;
#endif
 assert(geomaris_pchip_segment_q(-4688,13868,13698,8840,51978,&out)&&out==13760);assert(geomaris_pchip_segment_q(-3468,-25253,-30053,6286,33939,&out)&&out==-28729);
 assert(!geomaris_pchip_segment_q(0,0,0,0,65537,&out));assert(!geomaris_pchip_segment_q(0,0,0,0,0,0));
 for(int k=0;k<curve_count;k++){
  int16_t y[4];for(int j=0;j<4;j++)y[j]=(int16_t)rnd();
  int up=y[2]>=y[1],prev=0;
  for(uint32_t t=0;t<=65536;t++){
   assert(geomaris_pchip_segment_q(y[0],y[1],y[2],y[3],t,&out));
   if(out<(y[1]<y[2]?y[1]:y[2])||out>(y[1]>y[2]?y[1]:y[2]))outside++;
   if(t && (up?out<prev:out>prev)){if(nonmono==0)printf("first nonmonotone: y=%d,%d,%d,%d t=%u prev=%d out=%d\n",y[0],y[1],y[2],y[3],(unsigned)t,prev,out);nonmono++;}
   if(t==0)assert(out==y[1]);
   if(t==65536)assert(out==y[2]);
   prev=out;n++;
  }
 }
 for(int i=0;i<random_count;i++){
  int16_t y0=(int16_t)rnd(),y1=(int16_t)rnd(),y2=(int16_t)rnd(),y3=(int16_t)rnd();uint32_t t=rnd()%65537u;
  assert(geomaris_pchip_segment_q(y0,y1,y2,y3,t,&out));
  {long double v=ideal(y0,y1,y2,y3,t),f=fabsl(v),q=floorl(f),r=f-q;int64_t rounded=(int64_t)q;if(r>0.5L||(r==0.5L&&(rounded&1)))rounded++;if(v<0)rounded=-rounded;int err=(int)llabs((long long)out-rounded);if(err>maxerr)maxerr=err;}
 }
 printf("%d full fraction sweep calls + seeded cases; max oracle error %d LSB; nonmonotone transitions=%d out-of-range=%d\n",n,maxerr,nonmono,outside);return n!=curve_count*65537;
}
