#include "geomaris/geomaris_incircle2_exact_i32.h"
#include <assert.h>
#include <stdint.h>

typedef struct {int32_t x,y;} point;
static int orient_small(point a,point b,point c){int64_t d=(int64_t)(b.x-a.x)*(c.y-a.y)-(int64_t)(b.y-a.y)*(c.x-a.x);return(d>0)-(d<0);}
static int det_small(point a,point b,point c,point p){int64_t ax=a.x-p.x,ay=a.y-p.y,bx=b.x-p.x,by=b.y-p.y,cx=c.x-p.x,cy=c.y-p.y;int64_t d=(ax*ax+ay*ay)*(bx*cy-cx*by)+(bx*bx+by*by)*(cx*ay-ax*cy)+(cx*cx+cy*cy)*(ax*by-bx*ay);return(d>0)-(d<0);}
int main(void){point p[9];int32_t x,y;unsigned n=0u,i,j,k,l;int8_t got=77;
 for(x=-1;x<=1;++x)for(y=-1;y<=1;++y)p[n++]=(point){x,y};
 for(i=0;i<9u;++i)for(j=0;j<9u;++j)for(k=0;k<9u;++k)for(l=0;l<9u;++l){int o=orient_small(p[i],p[j],p[k]);got=77;if(o==0){assert(!geomaris_incircle2_exact_i32(p[i].x,p[i].y,p[j].x,p[j].y,p[k].x,p[k].y,p[l].x,p[l].y,&got));assert(got==77);}else{assert(geomaris_incircle2_exact_i32(p[i].x,p[i].y,p[j].x,p[j].y,p[k].x,p[k].y,p[l].x,p[l].y,&got));assert(got==det_small(p[i],p[j],p[k],p[l]));}}
 assert(geomaris_incircle2_exact_i32(0,0,4,0,0,4,1,1,&got)&&got==1);
 assert(geomaris_incircle2_exact_i32(0,0,4,0,0,4,4,4,&got)&&got==0);
 assert(geomaris_incircle2_exact_i32(0,0,4,0,0,4,5,5,&got)&&got==-1);
 assert(geomaris_incircle2_exact_i32(INT32_MIN,INT32_MIN,INT32_MAX,INT32_MIN,INT32_MIN,INT32_MAX,-1,-1,&got)&&got==1);
 got=77;assert(!geomaris_incircle2_exact_i32(0,0,1,1,2,2,0,2,&got)&&got==77);
 assert(!geomaris_incircle2_exact_i32(0,0,1,0,0,1,0,0,0));
 return 0;}
