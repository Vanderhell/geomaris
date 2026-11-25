#include "geomaris/geomaris_line_side_i32.h"
#include <assert.h>
#include <stdint.h>
int main(void)
{
    int8_t side=9;
    assert(geomaris_experiment_line_side_i32(INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX,INT32_MIN,INT32_MAX,&side)&&side==1);
    assert(geomaris_experiment_line_side_i32(INT32_MAX,INT32_MAX,INT32_MIN,INT32_MIN,INT32_MIN,INT32_MAX,&side)&&side==-1);
    for(int32_t ax=-2;ax<=2;++ax)for(int32_t ay=-2;ay<=2;++ay)
      for(int32_t bx=-2;bx<=2;++bx)for(int32_t by=-2;by<=2;++by)
       for(int32_t px=-2;px<=2;++px)for(int32_t py=-2;py<=2;++py){
        int64_t determinant=(int64_t)(bx-ax)*(py-ay)-(int64_t)(by-ay)*(px-ax);
        if(ax==bx&&ay==by)assert(!geomaris_experiment_line_side_i32(ax,ay,bx,by,px,py,&side));
        else assert(geomaris_experiment_line_side_i32(ax,ay,bx,by,px,py,&side)&&side==(int8_t)((determinant>0)-(determinant<0)));
       }
    side=9;assert(!geomaris_experiment_line_side_i32(1,2,1,2,3,4,&side)&&side==9);
    assert(!geomaris_experiment_line_side_i32(0,0,1,1,2,2,0));
    return 0;
}
