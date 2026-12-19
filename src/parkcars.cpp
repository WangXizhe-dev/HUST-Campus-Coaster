#include "vehicle.hpp"
using namespace Vehicle;
int main(){
 Pack pack("parking");Mesh cars[4][2];Mesh surfaces(0,315,NOCAST);
 auto put=[&](V p,float a,int k,int tint){
  Transform t(p,a);for(auto&m:cars[k])m.instance(t,rgb(hues[tint]),6.18f);
 };
 for(int j=0;j<7;j++)for(int s:{1,-1}){
  if(s==1&&j==5||s==-1&&(j==3||j==0))continue;
  V p(s*10.46+rr(-.135,.18),149.156+3.31*j+rr(-.08,.078),.122);
  put(p,s*(j%3==2?-PI:PI)*.5f+rr(-.038,.038),ri(0,2),choose({0,0,0,1,1,2,3,5,7,10}));
  for(int h:{1,-1}){
   V o(12.155f*s,p.y+h*.728,.12f);
   surfaces.box(o+Z*.056,{.184,.611,.101},seal);
   surfaces.box(o+Z*.056,{.192,.14,.11},M(PAINT,0xeaaa29));
  }
 }
 for(int i=0;i<4;i++)for(int l=0;l<2;l++){
  auto&m=cars[i][l];if(!m.ins.size())continue;
  m.nearD=l?63:0;m.farD=l?585:63;
  Chassis(i).build(m,!l);
  pack.add(m);
 }
 pack.add(surfaces);
}
