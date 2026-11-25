#include <stddef.h>
#include "geomaris/geomaris_binary_bbox_update_i32.h"
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
static uint32_t rng_state=UINT32_C(0x3516f00d);
static uint32_t next_u32(void){rng_state^=rng_state<<13;rng_state^=rng_state>>17;rng_state^=rng_state<<5;return rng_state;}
int main(void)
{
    int32_t pts[25][2]; unsigned i,j;
    for(i=0;i<25u;++i){pts[i][0]=(int32_t)(i/5u)-2;pts[i][1]=(int32_t)(i%5u)-2;}
    for(i=0;i<25u;++i)for(j=0;j<25u;++j){
        geomaris_bbox_accumulator2_i32 s={false,{0,0,0,0}};
        int32_t minx=pts[i][0]<pts[j][0]?pts[i][0]:pts[j][0];
        int32_t maxx=pts[i][0]>pts[j][0]?pts[i][0]:pts[j][0];
        int32_t miny=pts[i][1]<pts[j][1]?pts[i][1]:pts[j][1];
        int32_t maxy=pts[i][1]>pts[j][1]?pts[i][1]:pts[j][1];
        CHECK(geomaris_binary_bbox_update_i32(&s,pts[i][0],pts[i][1]));
        CHECK(geomaris_binary_bbox_update_i32(&s,pts[j][0],pts[j][1]));
        CHECK(s.bounds.min_x==minx&&s.bounds.max_x==maxx&&s.bounds.min_y==miny&&s.bounds.max_y==maxy);
    }
    {
        geomaris_bbox_accumulator2_i32 s={false,{0,0,0,0}};
        CHECK(geomaris_binary_bbox_update_i32(&s,INT32_MIN,INT32_MIN));
        CHECK(geomaris_binary_bbox_update_i32(&s,INT32_MAX,INT32_MAX));
        CHECK(s.bounds.min_x==INT32_MIN&&s.bounds.max_x==INT32_MAX&&s.bounds.min_y==INT32_MIN&&s.bounds.max_y==INT32_MAX);
    }
    {
        geomaris_bbox_accumulator2_i32 s={false,{0,0,0,0}};int32_t minx=0,maxx=0,miny=0,maxy=0;
        for(i=0;i<100000u;++i){int32_t x=(int32_t)next_u32(),y=(int32_t)next_u32();
            if(i==0u)minx=maxx=x,miny=maxy=y;else{if(x<minx)minx=x;if(x>maxx)maxx=x;if(y<miny)miny=y;if(y>maxy)maxy=y;}
            CHECK(geomaris_binary_bbox_update_i32(&s,x,y));
            CHECK(s.bounds.min_x==minx&&s.bounds.max_x==maxx&&s.bounds.min_y==miny&&s.bounds.max_y==maxy);
        }
        {geomaris_bbox_accumulator2_i32 before=s;CHECK(!geomaris_binary_bbox_update_i32(NULL,1,2));
         s.bounds.min_x=4;s.bounds.max_x=3;before=s;CHECK(!geomaris_binary_bbox_update_i32(&s,9,9));
         CHECK(s.bounds.min_x==before.bounds.min_x&&s.bounds.max_x==before.bounds.max_x&&s.bounds.min_y==before.bounds.min_y&&s.bounds.max_y==before.bounds.max_y&&s.initialized==before.initialized);}
    }
    puts("geomaris_binary_bbox_update_i32 experiment: PASS (625 point pairs, endpoints, 100,000 updates)");return 0;
}
