#include "park.hpp"
// Natatorium as surveyed in the architects' published elevation/section. Local x east, y along the nine roof bays.
const Transform sw(V(196.56,47.81),-.838*deg);
const float span=8.1017, yedge=span*4.5;
u32 grc=M(PANEL,0xe2e0db),ivory=M(PAINT,0xe2e1d6),shadow=M(PAINT,0x8f9191),dark=M(METAL,0x263236),sandM=M(PAINT,0xdeb286),steel=M(METAL,0xc8cacc),glz=M(GLASSGREEN,0x506065);
float profile(float z){
 return z<9.1?34.48-z*.3259f:z<14.94?31.52f-(z-9.1f)*.237f:30.135f+powf((z-14.94f)/8.1f,1.46f)*2.889f;
}
void ribbon(Trio&t,int side){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 // Front view of the east or west elevation
 t.set(sw.then(Transform(O,PI*.5f*side)));
 for(int i=-4;i<=4;i++){
  float x=i*span;
  auto point=[&](float dx,float z,float shift=0){return V(x+dx,-profile(z)-shift,z);};
  vector<V> prism={{0,.103},{.413,.212},{.608,.615},{2.608,9.144},{3.731,13.123},{3.953,14.441},{3.88,15.458},{3.454,16.59},{.636,22.558},{.456,22.929},{0,23.123}};
  vector<V>inside={{0,.977},{.16,1.286},{.217,1.65},{1.984,9.13},{3.012,12.99},{3.273,14.4},{3.203,15.158},{2.852,16.128},{.601,20.986},{.441,21.261},{0,21.475}};
  for(int s:{-1,1}){
   auto rim=[&](V v,float off){return point(s*v.x,v.y,off);};
   for(int k=0;k+1<prism.size();k++){
    V a=rim(prism[k],.08),aa=rim(prism[k+1],.08),c=rim(inside[k],.08),cc=rim(inside[k+1],.08);
    V deep=Y*1.03;
    b.quad(a,aa,cc,c,grc);
    b.quad(a+deep,c+deep,cc+deep,aa+deep,ivory);
    m.quad(a,aa,aa+deep,a+deep,ivory);
    m.quad(c,cc,cc+deep,c+deep,shadow);
    m.beam(a-Y*.016,aa-Y*.016,.057,.053,steel);
    m.beam(cc-Y*.016,c-Y*.016,.055,.041,steel);
    if(k>1&&k<8)d.beam(mixv(a,c,.5),mixv(aa,cc,.5),.034,.021,shadow);
   }
  }
  V p(x,-29.02,14.88);
  b.rect(p,X*span,Z*12.14,glz);
  for(int k=-2;k<3;k++)m.box(p+X*(k*1.57),{.118,.331,13.24},dark);
  for(int j=0;j<25;j++){
   float z=9.34+j*.485f;
   float w=z<=14.5?max(4.f,6.48f-(14.5f-z)*.474f):min(6.425f,(21.46f-z)*.945f);
   if(w<.2)continue;
   V v=point(0,z,-.321);
   m.obox(v,X*w,V(0,.354,.057),Z*.115,z<14.5?sandM:steel);
   if(z<14.5)m.box(v+Y*.129,{w,.064,.509},shade(sandM,.851));
   for(float q:{-.311f,.311f})d.box(v+X*w*q+Y*.111,{.044,.062,.523},frg);
  }
  if(i<4)for(int s:{-1,1}){
   V p=point(span*.5,18.78,.048),q=point(span*.5+s*.71,19.087,.073),u=point(span*.5+s*1.64,20.881,.074);
   V a=point(span*.5,13.27),c=point(span*.5+s*.405,16.22),v=point(span*.5+s*.817,17.384);
   b.quad(p,q,c,a,ivory);
   b.tri(c,q,v,grc);
   b.tri(q,u,v,grc);
  }
  if(side<0){
   for(int k=-2;k<=2;k++){
    V r(x+k*span*.2,-31.39,4.409);
    b.box(r,{.734,1.419,8.807},grc);
    m.box(r+V(0,-.726,0),{.024,.024,8.765},frg);
    for(int j=0;j<4;j++)m.rect(r+V(0,-.721,(j-1.5)*2.146),X*.654,Z*.009,shadow);
   }
  }
 }
 for(int i=-4;i<4;i++){
  float x=(i+.5f)*span;
  b.block(x,-30.237,9.107,span,2.01,.343,ivory);
  m.block(x,-30.822,8.738,span,1.154,.446,steel);
  m.block(x,-29.539,14.97,1.252,1.462,3.863,steel);
 }
 pane(t,{0,-28.93,4.503},72.092,8.956,45,4,dark,1,.082);
 for(int j=-6;j<=6;j++){
  m.box({j*5.4,-29.47,4.511},{.337,.807,9.013},ivory);
 }
 t.reset();
}
void shell(Trio&t){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 t.set(sw);
 b.block(0,0,-.12,57.141,69.912,18.41,M(GLASSGREY,0x29414c));
 for(int i=-4;i<=4;i++){
  float y=i*span;
  for(int s:{-1,1})for(int j:{-1,1}){
   V a(32.969*s,y,23.129),q(31.003*s,y+j*span*.5,18.551);
   b.quad(a,q,V(29.09*s,q.y,14.307),V(29.09*s,y,14.307),glz);
  }
  for(int k=0;k<40;k++){
   float u=(k-20)/20.f,v=u+.05f;
   auto ridge=[&](float u,float s){

    return V((32.951-1.981f*abs(s))*u,y+s*span*.5,23.11-4.498*abs(s)+.381f*(1-u*u));
   };
   auto top=[&](float u,float s){return ridge(u,s*.627f*max(0.f,1-1.92f*powf(u,4)));};
   for(float s:{-1.f,1.f}){
    V a=ridge(u,s),c=ridge(v,s),r=top(u,s),q=top(v,s);
    b.quad(a,c,q,r,M(PANEL,0xdcdedb));
    if(abs(u)<.88){
     V r1=top(u,-s),q1=top(v,-s);
     b.quad(r,q,q1,r1,M(GLASSBLUE,0x96b1c5));
     m.beam(q,r,.123,.117,steel);
     if(s>0&&k%2==0)m.beam(r+Z*.021,r1+Z*.021,.092,.104,steel);
    }
    m.beam(a+Z*.018,c+Z*.018,.085,.068,steel);
    if(k%2==1)d.beam(a,r,.023,.023,shadow);
   }
   m.beam(ridge(u,0)+Z*.03,ridge(v,0)+Z*.03,.198,.152,ivory);
  }
 }
 // The two end walls flare out and have triangular tracery
 for(int s:{-1,1}){
  t.set(sw.then(Transform(O,s>0?PI:0.f)));
  auto wall=[](float x,float z){return V(x,-yedge+.78f*max(0.f,(z-15.21f)/7.9f),z);};
  for(int k=0;k<23;k++){
   float z=k*1.001,q=z+1.001;
   float w=profile(z),h=profile(q);
   if(z>=7.99f)b.quad(wall(-w,z),wall(w,z),wall(h,q),wall(-h,q),grc);
   for(int j:{-1,1}){
    V a=wall(j*w,z),e=wall(j*h,q);
    b.quad(a,e,e+Y*1.298,a+Y*1.298,ivory);
    m.beam(a,e,.077,.054,steel);
   }
   if(z>8)m.beam(wall(-w,z),wall(w,z),.023,.018,M(PAINT,0xb5b4ac));
  }
  for(int k=-14;k<=14;k++)m.block(k*1.861,-yedge+.813,.093,.104,.499,7.899,frb);
  for(int k=0;k<3;k++)m.block(0,-yedge+.734,2.18+2.238*k,56.57,.677,.158,frg);
  b.block(0,-yedge+.601,7.907,63.117,1.304,.282,steel);
  m.block(0,-yedge+1.712,22.779,66.009,3.91,.41,ivory);
  pane(t,{0,-yedge+1.215f,4.08},59.52,7.839,46,4,dark,2,.076);
  for(int k=-8;k<=8;k++)m.block(k*3.59,-yedge+.76,0,.234,.489,8.009,grc);
  for(int k=-3;k<=3;k++)for(int j=0;j<13;j++){
   float x=-26.86+2.761*j;
   float z=14.884+1.309*k;
   float r=min(1.f,.1f+(12-j-abs(k)*1.26f)*.214f);
   if(r<.126)continue;
   float sign=(j+k)%2==0?1.f:-1.f;
   V c=wall(x,z)-Y*.513;
   float u=1.013*r;
   V dir=X*sign*u,v=Z*.901*u;
   V a=c-dir*.894-v,e=c-dir*.897+v,q=c+dir*.919;
   m.tri(a,e,q,M(PANEL,0x828889));
   V center=(a+e+q)/3;
   for(auto ab:vector<pair<V,V>>{{a,e},{e,q},{q,a}}){
    V x1=mixv(ab.first,center,.176),x2=mixv(ab.second,center,.176);
    m.quad(ab.first,ab.second,x2-Y*.067,x1-Y*.067,shade(grc,.954));
   }
  }
  if(s<0)lettering(m,"pool",{22.29,-yedge-.11,16.488},5.533,1.199,.163,M(PAINT,0xb22c1f));
 }
 t.reset();
}
void plaza(Trio&t){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 t.set(sw);
 b.block(40.096,0,-.082,33.07,82.421,.225,paving);
 for(int s:{-1,1})b.block(0,s*38.68,-.082,69.537,6.42,.21,paving);
 for(int k=0;k<22;k++){
  float x=45.106-k*.379;
  m.block(x,-3.02,.146,.389,30.974,.159*(k+1),M(92,0xc5b399));
  m.block(x+.156,-3.02,.147+.159*(k+1)-.053,.092,31.01,.053,shade(rock,.765));
 }
 b.block(32.695,6,.136,8.73,48.86,3.502,rock);
 b.block(40.23,23.969,.114,9.824,23.003,3.521,rock);
 b.block(37.144,3.89,3.619,.713,45.932,.133,M(92,0xc2b095));
 for(float y:{-18.841f,-13.f,-7.f,5.2f,12.44f}){
  V a(45.194,y,.294),e(37.083,y,3.641);
  m.beam(a,e,.114,.079,frg);
  handrail(m,a,e,1.001,1.481,frg,2);
 }
 t.set(sw.then(Transform(O,PI*.5)));
 b.block(23.14,-42.436,0,22.42,3.97,4.515,M(PLASTER,0x908e85));
 b.block(23.158,-44.803,3.722,22.474,2.126,.861,M(PLASTER,0x938f87));
 pane(t,{22.545,-44.447,1.928},16.32,3.473,20,2,frb,2,.072,1);
 lettering(m,"nat",{22.595,-45.894,4.124},11.102,.624,.095,M(PAINT,0xf4f2e9));
 handrail(m,{11.98,-45.165,4.567},{34.37,-45.165,4.567},1.061,1.61,frg,3);
 for(int k=-2;k<=2;k++)m.block(22.631+k*3.286,-44.634,.191,.209,.41,3.497,frg);
 t.reset();
}
int main(){Pack p("pool");Parts out(p);Trio t(out,sw.p,715,229);
 shell(t);ribbon(t,1);ribbon(t,-1);plaza(t);
}
