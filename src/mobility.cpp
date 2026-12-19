#include "vehicle.hpp"
using namespace Vehicle;
int main(){
 Pack output("traffic");
 Mesh all[6][3];
 ifstream in("traffic.dat");
 int k,tint,id=0;V xy,dir;
 while(in>>k>>tint>>xy.x>>xy.y>>dir.x>>dir.y){
  if(k>=4){k+=tint;tint=12+tint;}
  Chassis c(k);
  Transform tf(V(xy.x,xy.y,.069),-dir.perp(),dir,Z);
  for(auto&m:all[k])m.instance(tf,rgb(hues[tint]),6.f,{float(id),float((k==4?10.9:14.971)/c.r),0,0});
  ++id;
 }
 for(int k=0;k<6;k++){
  if(!all[k][0].ins.size())continue;
  Chassis c(k);
  for(int i=0;i<3;i++){
   Mesh &m=all[k][i];m.nearD=i==0?0:i==1?76:276;m.farD=i==0?76:i==1?276:1301;m.flags=TRAJECTORY;
   if(i<2)c.build(m,!i);
   else{
    m.block(0,0,.149,1.911*c.w,1.959*c.l,c.b-.119,painted);
    m.block(0,-.073*c.l,c.b,1.73*c.w,(k>=4?1.939:1.2)*c.l,c.h-c.b-.077,tinted);
    m.block(0,-.116*c.l,c.h-.08,1.533*c.w,(k>=4?1.817:.836)*c.l,.099,painted);
   }
   output.add(m);
  }
 }
}
