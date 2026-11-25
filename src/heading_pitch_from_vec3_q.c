#include "geomaris/geomaris_heading_pitch_from_vec3_q.h"
#include "geomaris_internal/geomaris_bearing2_q.h"
#include "geomaris_internal/q_hypot3.h"
#include <stddef.h>

#define ONE INT32_C(1073741824)
#define QUARTER UINT32_C(0x40000000)
bool geomaris_heading_pitch_from_vec3_q(const int32_t v[3],uint32_t *heading,int32_t *pitch){
    int32_t scaled[3],horizontal;uint32_t h,p;int32_t signed_p;
    uint64_t largest=0u;unsigned scale_bits=0u;
    if(v==NULL||heading==NULL||pitch==NULL)return false;
    for(unsigned i=0;i<3;i++){
        uint64_t mag;
        if(v[i]<-ONE||v[i]>ONE)return false;
        mag=v[i]<0?(uint64_t)(-(int64_t)v[i]):(uint64_t)v[i];
        if(mag>largest)largest=mag;
    }
    if(v[0]==0&&v[1]==0&&v[2]==0)return false;
    while(largest<UINT64_C(536870912)){largest*=2u;++scale_bits;}
    for(unsigned i=0;i<3;i++)scaled[i]=(int32_t)((int64_t)v[i]*(INT64_C(1)<<scale_bits));
    if(scaled[0]==0&&scaled[1]==0){h=0u;signed_p=scaled[2]>0?(int32_t)QUARTER:-(int32_t)QUARTER;}
    else{
        if(!geomaris_bearing2_q(0,0,scaled[0],scaled[1],&h)||!geomaris_q_hypot3(scaled[0],scaled[1],0,&horizontal))return false;
        if(horizontal==0)signed_p=scaled[2]<0?-(int32_t)QUARTER:(int32_t)QUARTER;
        else if(scaled[2]==0)signed_p=0;
        else{
            if(!geomaris_bearing2_q(0,0,horizontal,scaled[2],&p))return false;
            signed_p=p<=INT32_MAX?(int32_t)p:(int32_t)((int64_t)p-INT64_C(4294967296));
        }
    }
    *heading=h;*pitch=signed_p;return true;
}
