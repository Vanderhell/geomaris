#include "geomaris/geomaris_quat_angle_error_q.h"
#include "geomaris_internal/quat_normalize_q.h"
#include "geomaris_internal/geomaris_quat_conjugate_q.h"
#include "geomaris_internal/geomaris_quat_mul_q.h"
#include "geomaris_internal/q_hypot3.h"
#include <stddef.h>

#define QUARTER_TURN UINT32_C(0x40000000)
static const int64_t atan_turns_q32[31]={
536870912,316933406,167458907,85004756,42667331,21354465,10679838,5340245,
2670163,1335087,667544,333772,166886,83443,41722,20861,10430,5215,2608,
1304,652,326,163,81,41,20,10,5,3,1,1
};
static int64_t shift_zero(int64_t x,unsigned s){uint64_t m=x<0?(uint64_t)(-x):(uint64_t)x;int64_t q=(int64_t)(m>>s);return x<0?-q:q;}
static uint32_t atan2_phase(int32_t xq,int32_t yq){
    int64_t x,y,z=0;
    if(yq>=0&&xq>0&&(int64_t)yq*1024<=xq){
        uint64_t p=(uint64_t)(uint32_t)yq*UINT64_C(683565276);
        return (uint32_t)((p+(uint32_t)xq/2u)/(uint32_t)xq);
    }
    x=(int64_t)xq*INT64_C(1073741824);y=(int64_t)yq*INT64_C(1073741824);
    for(unsigned i=0;i<31;i++){int64_t sx=shift_zero(x,i),sy=shift_zero(y,i);if(y>0){x+=sy;y-=sx;z+=atan_turns_q32[i];}else if(y<0){x-=sy;y+=sx;z-=atan_turns_q32[i];}}
    if(z<0)return 0u;
    return z>(int64_t)QUARTER_TURN?QUARTER_TURN:(uint32_t)z;
}
bool geomaris_quat_angle_error_q(const int32_t a[4],const int32_t b[4],uint32_t *angle){
    int32_t na[4],nb[4],conj[4],rel[4],vector_norm;uint32_t half;
    if(a==NULL||b==NULL||angle==NULL)return false;
    if(!geomaris_quat_normalize_q(a,na)||!geomaris_quat_normalize_q(b,nb)||
       !geomaris_quat_conjugate_q(na,conj)||!geomaris_quat_mul_q(conj,nb,rel)||
       !geomaris_q_hypot3(rel[1],rel[2],rel[3],&vector_norm))return false;
    {int32_t scalar=rel[0]<0?-rel[0]:rel[0];half=atan2_phase(scalar,vector_norm);}
    if(half>QUARTER_TURN)half=QUARTER_TURN;
    *angle=half<<1;return true;
}
