#include "geomaris_internal/normalize_vector2.h"
#include "geomaris_internal/q_hypot2.h"
#include "geomaris_internal/q_div_round_even.h"
#include <limits.h>
bool geomaris_q_normalize_vector2_experiment(int32_t x,int32_t y,int32_t *ox,int32_t *oy){int32_t sx=x,sy=y,norm,nx,ny;if(!ox||!oy||ox==oy||(x==0&&y==0))return false;if(!geomaris_q_hypot2(sx,sy,&norm)){sx/=2;sy/=2;if(sx==0&&sy==0)return false;if(!geomaris_q_hypot2(sx,sy,&norm))return false;}while(norm<=INT32_MAX/2){sx=(int32_t)((int64_t)sx*2);sy=(int32_t)((int64_t)sy*2);if(!geomaris_q_hypot2(sx,sy,&norm))return false;}if(!geomaris_q_div_round_even(sx,norm,15u,&nx)||!geomaris_q_div_round_even(sy,norm,15u,&ny))return false;*ox=nx;*oy=ny;return true;}
