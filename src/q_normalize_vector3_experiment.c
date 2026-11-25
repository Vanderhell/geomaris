#include "geomaris_internal/normalize_vector3.h"
#include "geomaris_internal/q_hypot3.h"
#include "geomaris_internal/q_div_round_even.h"
#include <limits.h>
bool geomaris_q_normalize_vector3_experiment(int32_t x,int32_t y,int32_t z,int32_t *ox,int32_t *oy,int32_t *oz){int32_t sx=x,sy=y,sz=z,norm,nx,ny,nz;if(!ox||!oy||!oz||ox==oy||ox==oz||oy==oz||(x==0&&y==0&&z==0))return false;if(!geomaris_q_hypot3(sx,sy,sz,&norm)){sx/=2;sy/=2;sz/=2;if(sx==0&&sy==0&&sz==0)return false;if(!geomaris_q_hypot3(sx,sy,sz,&norm))return false;}while(norm<=INT32_MAX/2){sx=(int32_t)((int64_t)sx*2);sy=(int32_t)((int64_t)sy*2);sz=(int32_t)((int64_t)sz*2);if(!geomaris_q_hypot3(sx,sy,sz,&norm))return false;}if(!geomaris_q_div_round_even(sx,norm,15,&nx)||!geomaris_q_div_round_even(sy,norm,15,&ny)||!geomaris_q_div_round_even(sz,norm,15,&nz))return false;*ox=nx;*oy=ny;*oz=nz;return true;}
