#include "geomaris/geomaris_orientation_error_vec3_q.h"
#include "geomaris_internal/quat_normalize_q.h"
#include "geomaris_internal/geomaris_quat_conjugate_q.h"
#include "geomaris_internal/geomaris_quat_mul_q.h"
#include "geomaris_internal/geomaris_quat_sign_canonical_q.h"
#include "geomaris_internal/q_hypot3.h"
#include "geomaris_internal/geomaris_bearing2_q.h"
#include <stddef.h>

#define ONE INT32_C(1073741824)
#define QUARTER_TURN UINT32_C(0x40000000)
#define PI_Q30 UINT64_C(3373259426)

static uint64_t round_div_even_u64(uint64_t n,uint64_t d)
{
    uint64_t q=n/d,r=n%d;
    if(r>d-r||(r==d-r&&(q&1u)))++q;
    return q;
}

static int64_t round_div_even_i64(int64_t n,uint64_t d)
{
    uint64_t m=n<0?(uint64_t)(-n):(uint64_t)n;
    int64_t q=(int64_t)round_div_even_u64(m,d);
    return n<0?-q:q;
}

bool geomaris_orientation_error_vec3_q(const int32_t current[4],
                                 const int32_t target[4],int32_t output[3])
{
    int32_t c[4],t[4],conj[4],relative[4],normalized_relative[4],canonical[4],unit[4];
    int32_t vector_norm,result[3];
    uint32_t half_phase;
    uint64_t angle_phase,angle_rad_q16;
    if(current==NULL||target==NULL||output==NULL)return false;
    for(unsigned i=0u;i<4u;++i)
        if(current[i]<-ONE||current[i]>ONE||target[i]<-ONE||target[i]>ONE)return false;
    if(!geomaris_quat_normalize_q(current,c)||!geomaris_quat_normalize_q(target,t)||
       !geomaris_quat_conjugate_q(c,conj)||!geomaris_quat_mul_q(t,conj,relative)||
       !geomaris_quat_normalize_q(relative,normalized_relative)||
       !geomaris_quat_sign_canonical_q(normalized_relative,canonical))return false;
    if(!geomaris_q_hypot3(canonical[1],canonical[2],canonical[3],&vector_norm))return false;
    if(vector_norm==0){result[0]=result[1]=result[2]=0;}
    else{
        int32_t qv[4]={0,canonical[1],canonical[2],canonical[3]};
        if(!geomaris_quat_normalize_q(qv,unit)||
           !geomaris_bearing2_q(0,0,canonical[0],vector_norm,&half_phase))return false;
        if(half_phase>QUARTER_TURN)half_phase=QUARTER_TURN;
        angle_phase=(uint64_t)half_phase*2u;
        angle_rad_q16=round_div_even_u64(angle_phase*PI_Q30,UINT64_C(35184372088832));
        for(unsigned i=0u;i<3u;++i)
            result[i]=(int32_t)round_div_even_i64((int64_t)unit[i+1u]*(int64_t)angle_rad_q16,
                                                  UINT64_C(1073741824));
    }
    output[0]=result[0];output[1]=result[1];output[2]=result[2];
    return true;
}
