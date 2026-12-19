#include "daily.hpp"
#include "mopeds.hpp"
using namespace Daily;
#include "incline.hpp"
int main(){
 Pack p("people");
 ifstream f("actors.dat");int type,id;float x,y,z,a,scale,time,speed,duration;
 map<pair<int,int>,array<Mesh,2>> groups;
 int cnt=0;
 while(f>>type>>id>>x>>y>>z>>a>>scale>>time>>speed>>duration){
  if(type==4){
   u32 k=u32(int(x*531))*73856093u ^ u32(int(y*671))*19349663u ^ 76294u;k^=k>>13;
   // The marked share-bike rows are denser and bright yellow/blue. The nearer rows
   // belong to personal machines. Do not alter the verified footprint or collision model.
   float frac=(x>1230&&y>672&&y<759)?(x>1256?.76f:.493f):(x>1186&&y>809?.761f:.305f);
   if(float(k%101)<frac*100)id=10+int((k>>8)%10);
  }
  Transform t({x,y,z},a);float grade=roadGrade(x,y,type);t.y.z=grade*t.y.x;t.z=unit(cross(t.x,t.y));t.x*=scale;t.y*=scale;t.z*=scale;
  float flag=type==0?2.f:type==2?1.8f:type==3?2.3f:0.f;
  for(Mesh&m:groups[{type,id}]){
   m.instance(t,V(1),flag,{time,speed/scale,duration,speed*duration});
  }
  cnt++;
 }
 for(auto&[key,ms]:groups){
  auto [k,id]=key;
  for(int j=0;j<2;j++){
   auto&m=ms[j];m.nearD=j?52:0;m.farD=j?213:52;
   if(k==4&&id>=10)parkedEV(m,id-10,!j);else if(k==4)bicycle(m,id,!j,true);
   else{Student body(k,id,!j);body.build(m);}
   m.flags=k==4||k==1?0:ACTOR;
   p.add(m);
  }
 }
 cerr<<"campus: "<<cnt<<"\n";
}
