#pragma once
// Hand-painted vehicle barriers, based on the line visible in the October campus series.
void ceramics(Trio&t){
 auto&m=t.m;auto&d=t.d;
 const u32 glazes[]={0x34659a,0xcdab69,0xb5c4b8,0x3371b2,0xa7bab2,0x96aab1,0x398dbb,0xc3c1a8,0xb3c4b7,0x3e71a9,0xc3c7b3};
 for(int k=-5;k<=5;k++){
  V p(122.751,1.732+k*1.854,.104);
  m.frustum(p,p+Z*.09,.207,.175,M(91,0x75796e),20);
  V c=p+Z*.301f;
  u32 blue=glazes[k+5];
  float rad=.241;
  int lod=24,rows=22;
  m.orb(c,{rad,rad,rad},M(ENAMEL,blue),lod,rows);
  const u32 inks[]={0x617c71,0x869b5b,0x3c5960,0x72838a,0x768966,0x6a7263,0x476d7b,0x826b41,0x687579,0x24457e,0x628865};
  for(int j=0;j<=rows;j++)for(int i=0;i<=lod;i++){
   auto&v=m.v[m.v.size()-(lod+1)*(rows+1)+j*(lod+1)+i];
   float a=tau*i/lod,h=2.f*j/rows-1;
   float peak=.214*sinf(4*a+k)+.123*cosf(7*a-1.6f*k)+.078*sinf(10*a+.8f*k)-.14;
   float v0=sat((h-peak+.12)*7);
   u32 landscape=h<-.4?blend(0x567565,0xc7ccb0,.54+.39*sinf(15*h)):inks[k+5];
   v.c=M(ENAMEL,blend(landscape,blend(0xe4ddca,blue,sat(h+.28+.175f*sinf(5*a+2*h))),v0));
  }
  d.ring(c-Z*.127,X,Y,.207,.007,M(PAINT,0xe3d494),24,4);
 }
}
// Plaque and illuminated exit pictograms refer to the current (2026) wayfinding system.
void wayfinding(Trio&t){
 auto&d=t.d;auto&m=t.m;
 u32 navy=M(PAINT,0x152334),chalk=M(PAINT,0xe8eced);
 for(int sign:{-1,1}){
  V ctr(sign*2.293,29.484,3.546);
  for(int s:{-1,1})d.pole(ctr+V(s*.508,0,.2),.317,.014,frg,6);
  m.box(ctr,{1.648,.096,.437},navy);
  d.box(ctr-Z*.195,{1.654,.108,.043},frg);
  V org=ctr-Y*.054;
  lettering(d,"HUST",org+V(-.252,0,.098),.548,.085,.003,chalk);
  d.box(org+V(.049,0,.098),{.009,.013,.081},chalk);
  lettering(d,"W12",org+V(.319,0,.098),.487,.073,.003,chalk);
  lettering(d,"hallway",org+V(0,0,-.077),.765,.139,.002,chalk);
  for(int j:{-1,1}){
   V a=org+V(.627*j,0,-.07);
   d.box(a,{.142,.007,.012},chalk);
   for(int e:{-1,1})d.beam(a+X*j*.071,a+Z*e*.048+X*.028*j,.008,.013,chalk);
  }
  V v(3.853*sign,40.431,3.618);
  m.box(v,{.631,.121,.254},M(PAINT,0x0b5749));
  d.pole(v+Z*.125,.266,.017,frg,6);
  u32 lit=M(LAMP,0x57d489);
  d.box(v-Y*.062,{.552,.01,.176},M(PAINT,0x168759));
  lettering(d,"exit",v-Y*.074,.434,.113,.002,lit);
 }
}
