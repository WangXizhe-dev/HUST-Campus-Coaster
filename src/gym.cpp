#include "park.hpp"
// 光谷体育馆 — radial seating bowl, 106 m north-south truss and separate training hall.
Transform gg(V(462.23,59.14),.066*deg);
u32 zinc=M(METAL,0xd4d8d9),slate=M(PANEL,0x9d9d96),curtain=M(GLASSBLUE,0x486572),strut=M(METAL,0xc7cacc),dark=M(METAL,0x455358),sandstone=M(TILE,0xc6b69c),pa=M(92,0xbdb4a4);
float arch(float y){return 27.98f-18.52f*(y*y)/(52.9*52.9);}
void gym(Parts&out){
 Trio t(out,gg.p,727,213);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 t.set(gg);
 float w=26.419;
 // Silver rolled standing seams and the two inset east/west shells.
 for(int j=0;j<72;j++){
  float y=(j-36)*52.9/36.f,a=(j-35)*52.9/36.f;
  V p(0,y,arch(y)),q(0,a,arch(a));
  b.quad(p-X*w,p+X*w,q+X*w,q-X*w,M(METAL,0xd0d5d6));
  b.quad(p-X*w-Z*.77,q-X*w-Z*.77,q+X*w-Z*.77,p+X*w-Z*.77,dark);
  for(int s:{-1,1}){
   V l=p+X*w*s,r=q+X*w*s;
   b.quad(l,r,r-Z*.914,l-Z*.914,strut);
   m.beam(l+Z*.083,r+Z*.083,.2,.227,zinc);
   m.beam(l-Z*.896,r-Z*.896,.239,.071,frb);
   if(abs(y)<44){
    V g=l-X*s*1.017,h=r-X*s*1.017;
    b.quad(g-Z*.762,h-Z*.762,h.height(7.25),g.height(7.25),shade(curtain,.73f));
    m.beam(g-Z*.714,g.height(8.2),.191,.18,strut);
   }
  }
  if(j%3==0)m.beam(p-X*w,p+X*w,.033,.033,shade(zinc,.79));
  for(int i=-46;i<47;i++)d.beam(p+V(.565*i,0,.012),q+V(.565*i,0,.012),.032,.048,frw);
 }
 for(int s:{-1,1}){
  for(int j=0;j<40;j++){
   float a=(j-20)*.957/20,q=(j-19)*.957/20;
   auto at=[&](float theta,float rad,float z){return V(s*rad*cosf(theta),rad*sinf(theta),z);};
   V p=at(a,45.09,14.752),r=at(q,45.09,14.752);
   V px(25.45*s,p.y,17.862),rx(25.45*s,r.y,17.862);
   b.quad(p,px,rx,r,M(METAL,0xbfc7c8));
   m.beam(p+Z*.03,px+Z*.03,.073,.085,zinc);
   m.quad(p,r,r-Z*.887,p-Z*.887,slate);m.beam(p,r,.265,.191,zinc);
   m.beam(p-Z*.762,r-Z*.762,.157,.146,frb);
   V v=at(a,43.997,13.936),u=at(q,43.997,13.936);
   b.quad(v.height(4.1),u.height(4.1),u,v,shade(curtain,rr(.83,1.04)));
   b.quad(v.height(.013),u.height(.013),u.height(4.1),v.height(4.1),M(WALL,0xa4a198));
   for(int h=0;h<6;h++)m.beam(v.height(4.082+h*1.697),u.height(4.082+h*1.697),.19,.108,h==0?strut:frb);
   m.beam(v.height(4.1),v,.161,.194,frg);
   if(j%3==0)b.beam(v.height(.2)+X*s*.528,v-Z*.01+X*s*.38,.371,.598,M(PAINT,0xe5e2d7));
  }
  // Rectangular end elevations at the spring lines
  t.set(gg.then(Transform(O,(s==1?PI:0))));
  b.block(0,-40.416,0,54.511,7.533,8.016,slate);
  pane(t,{0,-44.31,5.444},51.794,6.507,32,3,dark,2,.09,1);
  for(int j=-3;j<=3;j++){
   V base(j*8.419,-53.64,.28),top(j*8.419,-48.146,10.93);
   b.beam(base,top,1.168,1.315,sandstone);
   m.beam(base+Y*.981,top+Y*.85,1.045,1.365,slate);
   for(int k=0;k<9;k++)d.beam(mixv(base,top,.11*k),mixv(base,top,.11*k)+Z*.065,1.209,1.337,M(PAINT,0x847d72));
  }
  b.block(0,-50.801,8.475,53.029,4.189,1.036,strut);
  for(int j=0;j<2;j++)for(int k=-3;k<=3;k+=2){
   float x=(j==0?3.53:3.919)*k,y=(j==0?-23.55:-38.62),h=arch(y)+.548;
   float w0=j?6.45:5.886;
   V center(x,y,h);
   b.box(center-Z*1.383,{w0,6.17,2.916},frg);
   m.box(center+Z*.121,{w0+.151,6.376,.111},zinc);
   pane(t,center-Y*3.121-Z*1.044,w0-.191,2.009,6,2,frb,2,.056);
   for(int q=-5;q<=5;q++)d.beam(center+V(q*.484,-3.19,.162),center+V(q*.484,3.19,.162),.031,.041,frw);
  }
  if(s<0){
   lettering(m,"gg",{0,-52.247,10.444},30.87,1.268,.188,M(PAINT,0xbc241c));
   for(int j=-5;j<=5;j++)m.box({j*2.893,-52.059,10.101},{.054,.057,1.881},dark);
   m.box({0,-52.073,9.784},{31.26,.186,.137},frb);
  }
  for(int k=0;k<16;k++){
   float y=-63.117+.36*k;
   m.block(0,y,.15,34.401,.399,.044+.151*k,pa);
   m.block(0,y-.152,.149+.151*k,34.435,.154,.054,slate);
  }
  for(int j=-2;j<=2;j++)handrail(m,{j*8.512,-63.04,.241},{j*8.512,-57.471,2.634},1.061,1.216,frg);
  b.block(0,-49.634,0,34.427,16.201,2.617,pa);
  t.set(gg);
 }
 // adjoining training hall
 b.block(59.764,1.31,.081,28.566,43.344,9.251,slate);
 for(int k=-10;k<10;k++){
  auto ap=[](int i){return V(59.882,1.31+i*2.207,13.641-i*i*.0311);};
  V p=ap(k),q=ap(k+1);
  b.quad(p-X*14.878,p+X*14.878,q+X*14.878,q-X*14.878,zinc);
  for(int s:{-1,1}){
   V l=p+X*14.739*s,h=q+X*14.739*s;
   b.quad(l.height(3.9),h.height(3.9),h,l,curtain);
   m.beam(l,l.height(3.96),.104,.112,frg);
  }
 }
 // West facing sloping concourse over a service storey and the waterside covered colonnade
 t.reset();
 V anchor(381.12,64.21);
 V e=unit(V(30,-42)),n=e.perp();
 t.set(Transform(anchor,e,n,Z));
 for(int j=0;j<53;j++){
  float z=4.211;float d1=j<22?16.922f-j*.324f:9.952f;
  V start(j,0,z),end(j+1.f,0,z);
  b.quad(start-Z*4.266,end-Z*4.266,end,start,M(TILE,0xa59477));
  b.quad(start,end,end+Y*d1,start+Y*d1,sandstone);
  m.beam(start,end,.275,.231,pa);
  if(j%4==0)m.box(start+Z*1.963-Y*.12,{.441,.574,4.103},strut);
  m.beam(start+Z*3.84,end+Z*3.84,1.694,.159,curtain);
  for(float h:{.55f,1.07f,3.798f})m.beam(start+Z*h-Y*.51,end+Z*h-Y*.51,.108,.132,frg);
 }
 t.reset();
 vector<V>outline={{381,64.3},{398.5,76.8},{398.4,108.6},{429.4,108.8},{429.7,130.5},{446.6,130.7},{446.5,137.6},{478,137.6},{478,130.2},{495.9,130.4},{495.9,107.5},{536.6,106.9},{536.9,44.8},{519.1,44.7},{519.3,11.7},{496.7,11.5},{495.4,-6.4},{428.6,-10},{428.2,11.9},{393.2,9.9},{411,22.7}};
 for(int j=0;j<outline.size();j++){
  V p=outline[j],q=outline[(j+1)%outline.size()];
  b.tri(gg.p.height(.132),q.height(.132),p.height(.132),pa);
  m.beam(p+Z*.011,q+Z*.011,.292,.378,slate);
 }
}
void bridge(Parts&out){
 V a(335.1,39.982);vector<V>points={a,{329.1,47.5},{323.9,57.1},{321.3,66.7},{318.5,82.4},{318.21,89.16}};
 Trio t(out,a);
 for(int j=0;j+1<points.size();j++){
  V p=points[j],q=points[j+1],u=unit(q-p),v=u.perp();
  t.b.beam(p-u*.947-Z*.336,q+u*.947-Z*.336,13.415,.612,rock);
  for(int s:{-1,1}){
   V left=p+v*6.577*s,right=q+v*6.577*s;
   t.m.beam(left-u*.53,right+u*.53,.27,.263,pearl);
   handrail(t.m,left,right,1.088,1.144,frg,4);
   if(j>0)t.m.beam(left+Z*1.085,left+Z*1.085+(unit(p-points[j-1]).perp()-v)*6.577*s,.091,.095,frg);
  }
  for(int s:{-1,1})t.m.pole(p+v*4.68*s-Z*1.512,1.24,.621,rock,10);
 }
}
int main(){Pack p("gym");Parts out(p);gym(out);bridge(out);}
