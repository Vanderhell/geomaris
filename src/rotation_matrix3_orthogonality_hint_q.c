#include "geomaris/geomaris_rotation_matrix3_orthogonality_hint_q.h"
#include <stddef.h>
#define ONE INT32_C(1073741824)
static uint64_t abs_i64(int64_t value){return value<0?(uint64_t)(-(value+1))+1u:(uint64_t)value;}
bool geomaris_rotation_matrix3_orthogonality_hint_q(const geomaris_matrix3_q *matrix,uint64_t *output){uint64_t maximum=0;if(matrix==NULL||output==NULL)return false;for(unsigned i=0;i<9;i++)if(matrix->element[i]<-ONE||matrix->element[i]>ONE)return false;for(unsigned a=0;a<3;a++)for(unsigned b=a;b<3;b++){int64_t dot=0;for(unsigned k=0;k<3;k++)dot+=(int64_t)matrix->element[3*a+k]*matrix->element[3*b+k];if(a==b)dot-=INT64_C(1)<<60;uint64_t error=abs_i64(dot);if(error>maximum)maximum=error;}*output=maximum;return true;}
