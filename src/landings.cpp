// East landing of 喻岱桥. The follow-through is just visible as the carriage turns north.
// OSM 1228820973, 1483567143, 1483567159-60 and 1483567243. May 2026 forward POV 05:06–05:18,
// reverse road view 01:38–01:52. No archways above the road. Local kerb heights estimated.
#include "architecture.hpp"
#include "separator.hpp"
#include "join_lamp.hpp"
constexpr float L=22.2f;
const V mid=V(1619.34,849.15)+polar(-1.96f*deg,L),along=polar(-1.96f*deg),leftward=along.perp();
const u32 stone=M(PAVE,0xb9b1a3),asphalt=M(ASPH,0x605e5a),trunk=M(METAL,0x696a60),edge=M(CONCRETE,0xb4ada4),ivory=M(PAINT,0xe8e6df),yellow=M(PAINT,0xd8ac46),green=M(GRASS,0x81914c);
V axis(float s){
 float k=smooth(s/15),x=mid.x+s,y=mid.y+s*along.y;
 float taper=smooth((s-83.5f)/25);
 return {x,mixf(y,848.394f+.002f*s,k),.246f-.104f*smooth(s/15)-.124f*taper};
}
float planted(float x,int side){return 2.0f*smooth(x/7.f)*(1-smooth((x-(side>0?15.f:52.f))/5.f));}
float halfwidth(float x){return 9.175f+.252f*smooth(x/8.f)-5.7f*smooth((x-96)/12.f);}
V at(float x,float y,float z=0){
 float k=smooth(x/13.f);
 return axis(x)+unit(leftward*(1-k)+V(-.002,1,0)*k)*y+Z*z;
}
void stretch(Parts&o){
 Trio t(o,{1690,848},382,177);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 // Match the bearing and levels of the skews at the east abutment. Taper at the service road.
 for(int i=0;i<109;i++){
  float x=i,X2=x+1;
  for(int j:{-1,1}){
   float w=halfwidth(x),h=halfwidth(X2);
   bool crossing=x>=86&&x<90;
   auto slab=[&](float a,float a1,float c,float c1,float z,u32 col){
    b.quad(at(x,j*a,z),at(X2,j*a1,z),at(X2,j*c1,z),at(x,j*c,z),col,1.f,abs(c-a),x,0);
   };
   slab(0,0,w,h,0,asphalt);
   if(j==1&&x<85)slab(-.061,-.061,.061,.061,.017,yellow);
   if(crossing){
    for(int k=0;k<11;k++)slab(k*.837f+.18f,k*.837f+.18f,k*.837f+.589,k*.837f+.589,.02,ivory);
   }
   if(x>95)continue;
   V qa=at(x,j*w),qb=at(X2,j*h);
   bool gap=x>83.f&&x<93.f;
   if(gap){slab(w,h,w+5.5,h+5.5,.018,stone);continue;}
   float l=planted(x,j),r=planted(X2,j);
   slab(w,h,w+l,h+r,.159,green);
   float trail=3.5f+.284f*smooth(x/8);
   float trail1=3.5f+.284f*smooth(X2/8);
   slab(w+l,h+r,w+l+trail,h+r+trail1,.159,stone);
   m.beam(qa+Z*.079,qb+Z*.079,.155,.179,edge);
   m.beam(qa-Y*(.118*j)+Z*.006,qb-Y*(.118*j)+Z*.006,.127,.013,M(ASPH,0x515150));
   V a=at(x,j*(w+l+trail),.164),b1=at(X2,j*(h+r+trail1),.164);
   if(j<0&&x<59){
     // North rail of the playing field. Its access and low bollards face the hall.
     m.beam(a+Z*.014,b1+Z*.014,.133,.133,edge);
     for(float z:{.155f,.88f})m.beam(a+Z*z,b1+Z*z,.042,.048,trunk);
     for(int k=0;k<6;k++)d.pole(mixv(a,b1,k*.166667),.894,k?.014:.028,trunk,6);
   }
   if(j>0&&x>14&&x<83){
    V u=a.height(.155),v=b1.height(.155);
    b.quad(a,b1,v+Y*10,u+Y*10,stone,1.f,10,x,0);
   }
   if(j<0&&x>=58&&x<82&&i%2==0){
    V q=qa-Y*.566+Z*.16;m.pole(q,.492,.131,M(CONCRETE,0x95928e),12);
    m.pole(q+Z*.365,.041,.135,M(PAINT,0xcea434),12);
   }
   if(i%14==7){
    V p=at(x,j*(w-.25f),.009);d.box(p,{.846,.336,.013},M(METAL,0x64635e));
    for(int k=-5;k<=5;k++)d.box(p+X*(k*.068)+Z*.009,{.042,.286,.011},M(PAINT,0x292826));
   }
  }
 }
 for(int j:{-1,1}){
  for(int i=0;i<30;i++){
   V a=at(i*2.734f,j*4.07f),q=at((i+1)*2.734f,j*4.07f);
   JoinRail::hoops(m,d,a,q);
  }
  V a=at(82.02,j*4.07);
  m.frustum(a,a+Z*.735,.319,.268,M(PAINT,0xe7ab41),16);
  for(int k=0;k<16;k++)for(int n=0;n<3;n++){
   auto pt=[&](int x,int z){return a+polar(tau*x/16,.317f-z*.01f)+Z*(.138f+.153f*z);};
   m.quad(pt(k,n),pt(k+1,n),pt(k+1,n+1),pt(k,n+1),(k+n)%2?ivory:M(PAINT,0xc53a24));
  }
  for(float x:{19.48f,46.48f,73.48f})JoinLamps::fixture(m,at(x,j*10.22,.155),-Y*j,7.512);
 }
}
int main(){Pack p("landings");Parts out(p);stretch(out);}
