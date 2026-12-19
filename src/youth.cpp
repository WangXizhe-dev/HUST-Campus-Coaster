#include "park.hpp"
const Transform monument(V(-433.921,565.126),14.4*deg);
#include "granite.inc"
void railBlock(Trio&t,V a,V b,bool vertical){
 V axis=unit(b-a);
 V off=axis.perp();
 float l=dist(a,b);
 u32 post=M(PAINT,0xd4d2c7),trim=M(STEEL,0x9ea6a6);
 int seg=max(1,(int)ceil(l/2.05));
 t.m.beam(a+Z*1.043,b+Z*1.043,.139,.104,post);
 t.m.beam(a+Z*.185,b+Z*.185,.092,.076,post);
 for(int j=0;j<=seg;j++)t.m.box(mixv(a,b,j/(float)seg)+Z*.502,V(.114,.114,1.131),post);
 if(vertical){
  for(int j=0;j<seg*11;j++)t.d.pole(mixv(a,b,(j+.5f)/(seg*11)),1.01,.021,trim,6);
 }else for(float z:{.42f,.67f,.91f})t.d.beam(a+Z*z,b+Z*z,.047,.045,post);
}
void deckhouse(Parts&out){
 V p(-385.5,533.64);
 Transform house(p,39*deg);Trio t(out,p);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 vector<V>path={{-382,530.6},{-378.6,526.7},{-374.2,530.6},{-376.9,533.8},{-373.2,537.0},{-370.2,533.4},{-367.8,535.4},{-362.5,529.2}};
 walkway(t,path,1.565,.26,false);
 t.set(house);
 u32 grout=M(SAND,0x929486),paint=M(PLASTER,0xd8d7cb);
 vector<V>shape={{2.95,-1.48},{2.95,-4.62},{1.58,-4.62},{.02,-4.62},{-6.14,-4.56},{-6.12,1.14},{-3.58,1.12},{-3.57,4.49},{6.50,4.43},{6.49,-1.50}};
 deck(t,shape,.327,.489,paving,grout);
 for(int i=0;i<shape.size();i++){
  V a=shape[i],c=shape[(i+1)%shape.size()];
  if(i!=2)railBlock(t,a.height(.313),c.height(.313),true);
  if(i!=2&&i!=3)m.box(a*.86f-Z*.552,{.331,.358,1.221},grout);
 }
 V center(-.133,0);
 b.block(center.x,0,4.046,9.716,6.652,.341,paint);
 m.block(center.x,0,4.379,9.83,6.76,.084,pearl);
 m.block(center.x,0,4.452,9.44,6.53,.045,grout);
 for(int s:{-1,1}){
  m.block(-.13,s*2.53,3.743,8.46,.374,.35,paint);
  for(int j:{1,-1}){
   V a(-.133+3.989*s,2.53*j,.281);
   b.box(a+Z*1.841,{.337,.321,3.73},M(SAND,0xb0b0a2));
   m.box(a+Z*.103,{.439,.436,.225},grout);
  }
  m.block(-.13+s*3.99,0,3.752,.371,5.21,.347,paint);
  m.block(-.13+s*3.87,0,.267,.24,3.289,1.175,paint);
  m.block(-.13+s*3.87,0,3.449,.248,3.291,.487,paint);
  // perforated end panels with a pair of circular moon windows
  for(float j:{1.f,-1.f}){
   shield(m,house.then(Transform({-.13f+s*3.99f,0,0},s*PI*.5)),{j*.817,0,2.443},1.636,2.036,.24,paint);
  }
  t.set(house);
  for(float j:{1.f,-1.f})m.block(-.13f+s*3.823,j*1.616,.337,.41,.245,3.491,paint);
  m.block(-.118,s*2.925,.625,5.913,.472,.149,M(91,0x8a6351));
  for(int k=-1;k<2;k++)m.block(-.118+k*2.147,s*2.925,.313,.227,.346,.336,grout);
 }
 t.reset();
}
int main(){Pack b("youth");Parts out(b);memorial(out);deckhouse(out);}
