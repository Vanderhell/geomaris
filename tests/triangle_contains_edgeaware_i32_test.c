#include "geomaris/geomaris_triangle_contains_edgeaware_i32.h"
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    bool in=true;
    CHECK(geomaris_triangle_contains_edgeaware_i32(0,0,10,0,0,10,1,1,&in)&&in);
    CHECK(geomaris_triangle_contains_edgeaware_i32(0,0,10,0,0,10,5,0,&in)&&in);
    CHECK(geomaris_triangle_contains_edgeaware_i32(0,0,10,0,0,10,9,9,&in)&&!in);
    in=true;
    CHECK(!geomaris_triangle_contains_edgeaware_i32(0,0,1,1,2,2,1,1,&in)&&in);
    CHECK(!geomaris_triangle_contains_edgeaware_i32(0,0,1,0,0,1,0,0,0));
    return 0;
}
