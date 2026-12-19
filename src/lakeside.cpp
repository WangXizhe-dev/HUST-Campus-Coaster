#include "architecture.hpp"
int main(){
 Pack file("lakeside");Parts out(file);
 u32 cream=M(PLASTER,0xe2dacc),blue=M(GLASSBLUE,0x46556a),silt=M(PAVE,0xb4ada0);
 // Low waterside blocks at the southern end, offset from the high-rise roofs.
 for(int k:{0,1}){
  V p=k?V(1390,448.9):V(1336,463.93);
  Trio t(out,p,670,181);t.set(Transform(p,PI-.087f));
  auto &m=t.m;auto&b=t.b;
  int end=k?5:4;
  for(int i=0;i<end;i++){
   float x=(i-(end-1)*.5)*8.34;
   b.block(x,0,.03,8.34,11,10.7,i%2?cream:M(BRICK,0xa6775c));
   u32 roof=M(ROOF,0x655346);
   V h(x,0,12.56);b.tri({x+4.17,-5.51,10.7},h-Y*5.51,{x-4.17,-5.51,10.7},cream);
   for(int j:{-1,1}){
    V c=h+j*X*4.36-Z*2.1;
    b.quad(h-Y*5.83,c-Y*5.83,c+Y*5.83,h+Y*5.83,roof);
    b.beam(h-Y*5.83,c-Y*5.83,.189,.29,cream);
   }
   for(int j=0;j<3;j++){
    float z=.027+j*3.48;
    b.block(x,-6.36,z+.14,8.35,1.94,.239,cream);
    for(float s:{-1.f,1.f}){
     b.block(x+2.1*s,-5.576,z+.85,2.69,.29,2.25,blue);
     m.block(x+2.1*s,-5.733,z+.85,.09,.11,2.25,cream);
     b.block(x+s*3.99,-7.16,z,.33,.349,3.49,cream);
    }
    b.block(x,-7.15,z+.31,8.34,.19,.58,cream);m.block(x,-7.15,z+1.23,8.34,.094,.08,frg);
   }
  }
  t.reset();
 }
 // Northern bank now lives in bankbuildings.cpp
}
