#include <geomaris/geomaris_orientation_error_vec3_q.h>
#include <stddef.h>
#include <stdint.h>
#define ONE INT32_C(1073741824)
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
int main(void){
 int32_t current[4]={ONE,0,0,0},target[4]={ONE,0,0,0},out[3]={71,72,73};
 uint32_t seed=1392u;
 CHECK(!geomaris_orientation_error_vec3_q(NULL,target,out));
 CHECK(!geomaris_orientation_error_vec3_q(current,NULL,out));
 CHECK(!geomaris_orientation_error_vec3_q(current,target,NULL));
 CHECK(geomaris_orientation_error_vec3_q(current,target,out)&&out[0]==0&&out[1]==0&&out[2]==0);
 target[0]=759250125;target[3]=759250125;
 CHECK(geomaris_orientation_error_vec3_q(current,target,out));
 CHECK(out[0]==0&&out[1]==0&&out[2]>=INT32_C(102940)&&out[2]<=INT32_C(102944));
 target[0]=-target[0];target[3]=-target[3];
 {int32_t neg[3];CHECK(geomaris_orientation_error_vec3_q(current,target,neg));for(unsigned i=0;i<3;i++)CHECK(neg[i]==out[i]);}
 target[0]=0;target[1]=0;target[2]=0;target[3]=ONE;
 CHECK(geomaris_orientation_error_vec3_q(current,target,out));
 CHECK(out[0]==0&&out[1]==0&&out[2]==INT32_C(205887));
 target[0]=ONE;target[1]=target[2]=target[3]=0;
 current[0]=0;current[1]=ONE;current[2]=current[3]=0;
 CHECK(geomaris_orientation_error_vec3_q(current,target,out));
 CHECK(out[0]==INT32_C(205887)&&out[1]==0&&out[2]==0);
 current[1]=-ONE;
 {int32_t inv[3];CHECK(geomaris_orientation_error_vec3_q(current,target,inv));for(unsigned i=0;i<3;i++)CHECK(inv[i]==out[i]);}
 current[0]=ONE;current[1]=current[2]=current[3]=0;
 target[0]=ONE+1;out[0]=71;out[1]=72;out[2]=73;
 CHECK(!geomaris_orientation_error_vec3_q(current,target,out)&&out[0]==71&&out[1]==72&&out[2]==73);
 target[0]=target[1]=target[2]=target[3]=0;
 CHECK(!geomaris_orientation_error_vec3_q(current,target,out)&&out[0]==71&&out[1]==72&&out[2]==73);
 target[0]=ONE;target[1]=target[2]=target[3]=0;
 for(unsigned n=0;n<10000;n++){
  for(unsigned i=0;i<4;i++){seed=seed*UINT32_C(1664525)+UINT32_C(1013904223);current[i]=(int32_t)((int64_t)(seed%UINT32_C(2147483649))-ONE);seed=seed*UINT32_C(1664525)+UINT32_C(1013904223);target[i]=(int32_t)((int64_t)(seed%UINT32_C(2147483649))-ONE);}
  if(!(current[0]|current[1]|current[2]|current[3]))current[0]=1;
  if(!(target[0]|target[1]|target[2]|target[3]))target[0]=1;
  CHECK(geomaris_orientation_error_vec3_q(current,target,out));
  CHECK(out[0]>=-INT32_C(205888)&&out[0]<=INT32_C(205888));
  CHECK(out[1]>=-INT32_C(205888)&&out[1]<=INT32_C(205888));
  CHECK(out[2]>=-INT32_C(205888)&&out[2]<=INT32_C(205888));
 }
 return 0;
}
