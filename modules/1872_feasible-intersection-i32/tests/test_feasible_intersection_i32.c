#include <stddef.h>
#include "roundmath/feasible_intersection_i32.h"
#include "roundmath/range_intersects_i32.h"
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

static int reference(int32_t al,int32_t au,int32_t bl,int32_t bu,int32_t *lo,int32_t *hi)
{
    int32_t l=al>bl?al:bl,h=au<bu?au:bu;
    if(al>au||bl>bu||l>h)return 0;
    *lo=l;*hi=h;return 1;
}

int main(void)
{
    int32_t lo,hi,expected_lo=0,expected_hi=0;
    int al,au,bl,bu;
    uint32_t state=UINT32_C(0x1872a64d);
    unsigned i;
    lo=91;hi=92;
    assert(!pc_feasible_intersection_i32(0,1,3,4,&lo,&hi)&&lo==91&&hi==92);
    assert(!pc_feasible_intersection_i32(3,1,0,4,&lo,&hi)&&lo==91&&hi==92);
    assert(!pc_feasible_intersection_i32(0,1,2,3,&lo,&hi));
    assert(pc_feasible_intersection_i32(5,5,0,10,&lo,&hi)&&lo==5&&hi==5);
    assert(pc_feasible_intersection_i32(INT32_MIN,INT32_MAX,0,INT32_MAX,&lo,&hi)&&lo==0&&hi==INT32_MAX);
    assert(!pc_feasible_intersection_i32(0,1,0,1,&lo,&lo)&&lo==0);
    assert(!pc_feasible_intersection_i32(0,1,0,1,NULL,&hi));
    for(al=-3;al<=3;++al)for(au=-3;au<=3;++au)for(bl=-3;bl<=3;++bl)for(bu=-3;bu<=3;++bu){
        int want=reference(al,au,bl,bu,&expected_lo,&expected_hi);
        int got=pc_feasible_intersection_i32(al,au,bl,bu,&lo,&hi);
        assert(got==want);
        assert(got==pc_range_intersects_i32(al,au,bl,bu));
        if(got){int32_t rlo,rhi;assert(lo==expected_lo&&hi==expected_hi);
            assert(pc_feasible_intersection_i32(bl,bu,al,au,&rlo,&rhi)&&rlo==lo&&rhi==hi);}
    }
    for(i=0;i<200000u;++i){
        int32_t x[4];unsigned j;
        for(j=0;j<4;++j){state^=state<<13;state^=state>>17;state^=state<<5;x[j]=(int32_t)state;}
        if(x[0]>x[1]){int32_t t=x[0];x[0]=x[1];x[1]=t;}
        if(x[2]>x[3]){int32_t t=x[2];x[2]=x[3];x[3]=t;}
        {int want=reference(x[0],x[1],x[2],x[3],&expected_lo,&expected_hi);
         int got=pc_feasible_intersection_i32(x[0],x[1],x[2],x[3],&lo,&hi);
         assert(got==want);if(got)assert(lo==expected_lo&&hi==expected_hi);}
    }
    puts("feasible intersection tests passed (2401 exhaustive, 200000 seeded)");
    return 0;
}
