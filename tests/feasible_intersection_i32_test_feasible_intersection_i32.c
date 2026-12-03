#include <geomaris/geomaris_feasible_intersection_i32.h>
#include <stddef.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static int reference(int32_t al,int32_t au,int32_t bl,int32_t bu,int32_t *lo,int32_t *hi)
{
    int32_t l=al>bl?al:bl,h=au<bu?au:bu;
    if(al>au||bl>bu||l>h)return 0;
    *lo=l;*hi=h;return 1;
}

static int32_t from_bits(uint32_t bits)
{
    if (bits <= (uint32_t)INT32_MAX) return (int32_t)bits;
    return (int32_t)(-1 - (int32_t)(UINT32_MAX - bits));
}

int main(void)
{
    int32_t lo,hi,expected_lo=0,expected_hi=0;
    int al,au,bl,bu;
    uint32_t state=UINT32_C(0x1872a64d);
    unsigned i;
    lo=91;hi=92;
    CHECK(!geomaris_feasible_intersection_i32(0,1,3,4,&lo,&hi)&&lo==91&&hi==92);
    CHECK(!geomaris_feasible_intersection_i32(3,1,0,4,&lo,&hi)&&lo==91&&hi==92);
    CHECK(!geomaris_feasible_intersection_i32(0,1,2,3,&lo,&hi)&&lo==91&&hi==92);
    CHECK(geomaris_feasible_intersection_i32(5,5,0,10,&lo,&hi)&&lo==5&&hi==5);
    CHECK(geomaris_feasible_intersection_i32(INT32_MIN,INT32_MAX,0,INT32_MAX,&lo,&hi)&&lo==0&&hi==INT32_MAX);
    CHECK(!geomaris_feasible_intersection_i32(0,1,0,1,&lo,&lo)&&lo==0);
    CHECK(!geomaris_feasible_intersection_i32(0,1,0,1,NULL,&hi));
    for(al=-3;al<=3;++al)for(au=-3;au<=3;++au)for(bl=-3;bl<=3;++bl)for(bu=-3;bu<=3;++bu){
        lo=INT32_C(0x12345678);hi=INT32_C(0x23456789);
        int want=reference(al,au,bl,bu,&expected_lo,&expected_hi);
        int got=geomaris_feasible_intersection_i32(al,au,bl,bu,&lo,&hi);
        CHECK(got==want);
        if(got){int32_t rlo,rhi;CHECK(lo==expected_lo&&hi==expected_hi);
            CHECK(geomaris_feasible_intersection_i32(bl,bu,al,au,&rlo,&rhi)&&rlo==lo&&rhi==hi);}
        else CHECK(lo==INT32_C(0x12345678)&&hi==INT32_C(0x23456789));
    }
    for(i=0;i<200000u;++i){
        int32_t x[4];unsigned j;
        for(j=0;j<4;++j){state^=state<<13;state^=state>>17;state^=state<<5;x[j]=from_bits(state);}
        if(x[0]>x[1]){int32_t t=x[0];x[0]=x[1];x[1]=t;}
        if(x[2]>x[3]){int32_t t=x[2];x[2]=x[3];x[3]=t;}
        {lo=INT32_C(0x12345678);hi=INT32_C(0x23456789);int want=reference(x[0],x[1],x[2],x[3],&expected_lo,&expected_hi);
         int got=geomaris_feasible_intersection_i32(x[0],x[1],x[2],x[3],&lo,&hi);
         CHECK(got==want);if(got)CHECK(lo==expected_lo&&hi==expected_hi);else CHECK(lo==INT32_C(0x12345678)&&hi==INT32_C(0x23456789));}
    }
    puts("feasible intersection tests passed (2401 exhaustive, 200000 seeded)");
    return 0;
}
