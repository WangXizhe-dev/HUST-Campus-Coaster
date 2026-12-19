#pragma once
#include "geometry.hpp"
namespace Vehicle {
const u32 painted=M(ENAMEL), tire=M(LEATHER,0x202024),seal=M(PAINT,0x181b1f),black=M(PAINT,0x101317),shiny=M(CHROME,0xc1c4c6),alloy=M(STEEL,0xb4b3b3);
const u32 tinted=M(GLASSGREY,0x172331),rear=M(GLASSGREY,0x12191d),stop=M(LAMP,0xef180f),red=M(PAINT,0x9c1714),pearl=M(PAINT,0xeceef0),shine=M(LAMP,0xe0eaff),amber=M(LAMP,0xf69016);
const u32 hues[]={0xf2eee8,0x212124,0x414950,0xb7babe,0x8a939d,0x4d6a7f,0x942824,0xc2b8a7,0x679e9e,0x22344d,0xd0d3d7,0xd9923e,0xdfe9e2,0xeceadb};
struct Chassis{
 int k;
 float wb,r,w,h,b,l,rf,rb;
 Chassis(int type):k(type){
  // front axis faces along +Y. Half-tracks, wheelbase/2 and front/rear overhangs.
  switch(k){
   case 0:wb=1.402;r=.331;w=.928;h=1.476;b=.936;l=2.343;rf=.226;rb=-.89;break;
   case 1:wb=1.432;r=.368;w=.959;h=1.708;b=1.079;l=2.332;rf=.309;rb=-1.54;break;
   case 2:wb=1.472;r=.35;w=.974;h=1.457;b=.926;l=2.384;rf=.338;rb=-.98;break;
   case 3:wb=1.212;r=.295;w=.846;h=1.487;b=.902;l=1.893;rf=.24;rb=-.932;break;
   default:wb=2.973;r=.487;w=1.228;h=3.053;b=.985;l=5.543;rf=5.3;rb=-5.255;
  }
 }
 float W(float y)const{
  float f=fabs(y/l);
  return w*(1-.023f*f*f-.109f*powf(min(1.f,f),11.f)-.148f*powf(min(1.f,f),72.f));
 }
 float belt(float y)const{
  float t=y/l;
  return b-.045f*t-.029f*t*t-.164*powf(max(0.f,t),5.f)-.052f*powf(max(0.f,-t),5.f);
 }
 float arch(float y)const{
  float d=fabsf(fabsf(y)-wb);
  float lo=.171+(k==1?.049f:0);
  float a=r+.044f;
  if(d<a)return r+sqrtf(max(a*a-d*d,0.f));
  return mixf(r,lo,sat((d-a)/.078));
 }
 void wheel(Mesh&m,int side,int fore,bool hi){
  V N=X*side,c(w*side-.119f*side,fore*wb,r);
  float q=k==4?.142f:.106f;
  m.tube(c-N*q,c+N*q,r,tire,hi?24:12);
  m.frustum(c+N*q,c+N*(q+.028f),r,.865*r,tire,hi?24:12,3);
  V p=c+N*(q+.029f);
  if(!hi){m.tube(p,p+N*.012,.654*r,alloy,10);return;}
  m.frustum(p,p+N*.021,r*.719f,r*.679f,shiny,22,2);
  p+=N*.022;
  m.tube(p,p+N*.006,.644*r,seal,22);
  m.tube(p+N*.008,p+N*.014,.526*r,M(METAL,0x616164),18);
  m.tube(p,p+N*.042,.203*r,shiny,10);
  m.fx=fxcode(fore>0?41:42,wb/3.6,r/.6);
  int n=k==2?5:k==1?6:9;
  for(int j=0;j<n;j++){
   float a=j*tau/n;
   V v=Z*cosf(a)+Y*sinf(a),u=cross(v,N);
   V x=p+v*r*.127f+N*.041;
   V y=p+v*r*.673f+N*.016;
   m.quad(x-u*r*.156f,x+u*r*.158f,y+u*r*.199f,y-u*r*.018f,alloy);
   m.beam(x-u*r*.127f,y-u*r*.113f,r*.063,.012,shiny);
   if(k==4)m.tube(p+v*.102+N*.037,p+v*.102+N*.055,.017,tire,6);
  }
  m.fx=0;
 }
 void plate(Mesh&m,int dir,float z,float y){
  V o(0,y*dir,z);V N(0,dir,0);
  bool ev=k==2||k==3||k==4;
  m.box(o,{.486,.027,.159},black);
  m.box(o+N*.016,{.468,.013,.143},ev?M(PAINT,0x58af7b):M(PAINT,0x2850a5));
  for(int i=0;i<7;i++)m.box(o+N*.027+X*((i-3)*.059f),{.029f,.009f,.078f},ev?seal:pearl);
 }
 void coach(Mesh&m,bool hi){
  u32 paint=painted,strip=k==5?M(PAINT,0x55a286):M(PAINT,0x2675a2),hood=M(PAINT,0xdea435);
  m.block(0,0,.244,2*w,2*l,b-.21,paint);
  m.block(0,0,b,2*w-.038,2*l-.069,1.768,rear);
  m.block(0,0,2.729,2*w,2*l,.28,strip);
  m.block(0,.02,2.996,2*w-.074,2*l-.146,.104,paint);
  m.block(0,-1.409,3.091,1.851,4.447,.305,pearl);
  m.block(0,2.855,3.078,1.447,2.07,.165,pearl);
  for(int s:{1,-1}){
   m.block((w+.005f)*s,0,.439,.02,2*l,.126,strip);
   m.block((w+.009f)*s,0,.581,.017,2*l,.044,hood);
   for(int j:{1,-1})wheel(m,s,j,hi);
   V front(0,l*s,0);
   m.box(front+Z*1.904,V(2*w-.09,.055,1.654),tinted);
   if(s==1)m.box(front+Z*2.602+Y*.031,V(1.824,.045,.256),black);
   for(int h:{-1,1}){
    V c=front+V(.883*h,.024*s,.715);
    m.box(c,V(.334,.056,.152),s>0?shine:red);
    if(hi)m.box(c+Z*.116,V(.306,.035,.051),s>0?tinted:stop);
   }
   if(!hi)continue;
   plate(m,s,.534,l+.021);
   for(int j=0;j<8;j++){
    V o(w*s,-4.45+j*1.302,1.873);
    m.box(o,{.023,1.226,1.424},tinted);
    m.box(o+Z*.267,{.035,1.245,.04},seal);
   }
   for(int j=0;j<12;j++)m.box(V(w*s,.35-4.1,2.315)+Y*j*.072,{.033,.044,.344},seal);
   for(float y:{4.61f,-.681f})if(s==1){
    m.box({w+.018,y,1.559},{.043,1.316,2.533},black);
    for(int h:{-1,1})m.box({w+.053,y+.31*h,1.594},{.026,.515,2.141},tinted);
   }
   V a(w*s,l-.349,2.742),q=a+V(s*.286,.55,-.269);
   m.tube(a,q,.036,black,6);
   m.box(q-Z*.178,{.164,.168,.419},seal);
   for(int h:{-1,1})m.tube({h*.622,-1.447*s,3.387},{h*.622,-1.447*s,3.419},.466,alloy,16);
  }
 }
 void build(Mesh&m,bool hi){
  if(k>=4){coach(m,hi);return;}
  bool ev=k==2||k==3,hatch=k==3||k==1;
  int samples=hi?46:23;
  vector<float> ys;
  for(int i=0;i<=samples;i++)ys.push_back(l*(-cosf(PI*i/samples)));
  for(int side:{1,-1})for(float edge:{-1.f,1.f})for(float t:{-.066f,0.f,.08f})ys.push_back(side*wb+edge*(r+.044f+t));
  sort(ys.begin(),ys.end());
  for(int s:{-1,1}){
   V N=X*s;
   for(int i=0;i+1<ys.size();i++){
    float a=ys[i],d=ys[i+1];
    auto point=[&](float y,int level){
     float w1=W(y),z1=belt(y),z0=arch(y);
     float wh[]={.948f,.982f,.995f,1.f,.987f,.928f,.823f,.442f,0.f};
     float hh[]={z0,max(z0+.013f,min(z1-.013f,.297f)),mixf(z0,z1,.678f),mixf(z0,z1,.883f),z1-.026f,z1+.018f,z1+.047f,z1+.082f,z1+.091f};
     return V(wh[level]*w1*s,y,hh[level]);
    };
    for(int n=0;n<8;n++){
     V p=point(a,n),q=point(d,n),u=point(d,n+1),v=point(a,n+1);
     auto col=n==0&&(k==1||ev)?seal:painted;
     if(s==1)m.quad(p,q,u,v,col);else m.quad(q,p,v,u,col);
    }
    if(hi&&arch(a)>.241&&arch(d)>.241)m.beam(point(a,0),point(d,0),.035,.035,k==1?seal:painted);
   }
   m.box({0,0,.431},{w*1.55f,2*l-.152f,.474},seal);
   for(int a:{1,-1}){
    V c(w*s*.933f,wb*a,r);
    m.tube(c-N*.11,c,.99*r+.059f,tire,hi?20:10);
    wheel(m,s,a,hi);
   }
   // Tapered cabin and windows, black B pillar, continuous brightwork.
   float wf=w*(hatch?.823f:.737f);
   float af=l*(k==3?.64f:.586f),ab=-l*(hatch?.886f:.769f);
   auto sidepoint=[&](float u,float v){
    float y=mixf(ab,af,u),yy=mixf(rb,rf,u);
    V bot(s*W(y)*.951f,y,belt(y)+.024f);
    V top(s*(wf-.044f*powf(abs(2*u-1),4)),yy,h-.071f+.033f*sinf(u*PI));
    return mixv(bot,top,v)+N*(.016f*sinf(PI*v));
   };
   for(int row=0;row<3;row++){
    float v0[]={0,.038f,.941f,1};
    float uval[]={0,.045f,.141f,.396f,.46f,.902f,.956f,1};
    for(int j=0;j<7;j++){
     u32 col=row==0?shiny:row==2||j==0||j==6?painted:(j==3?seal:j==1&&hatch?rear:tinted);
     auto pt=[&](int a,int b){return sidepoint(uval[j+a],v0[row+b]);};
     m.quad(pt(0,0),pt(1,0),pt(1,1),pt(0,1),col);
    }
   }
   for(int j=0;j<6;j++){
    float u=j/6.f,v=(j+1)/6.f;
    auto roof=[&](float u,float a){return sidepoint(u,1)*V(a,1,1)+Z*((1-a*a)*.05f);};
    m.quad(roof(u,1),roof(v,1),roof(v,.67f),roof(u,.67f),painted);
    m.quad(roof(u,.67f),roof(v,.67f),roof(v,0),roof(u,0),painted);
    if(hi&&k==1)m.beam(roof(u,.86)+Z*.024,roof(v,.86)+Z*.024,.044,.039,shiny);
   }
   for(int hside:{-1,1}){
    int u=hside>0;
    for(int i=0;i<5;i++){
     float a=i*.2f,c=a+.2f;
     auto glass=[&](float x,int top){
      V edge=sidepoint(u,top);
      return V(edge.x*x,edge.y+(1-x*x)*hside*(top?.038:.126),edge.z+(1-x*x)*(top?.05:.108));
     };
     m.quad(glass(a,0),glass(c,0),glass(c,1),glass(a,1),hside>0?tinted:rear);
     if(hi)m.beam(glass(a,0),glass(c,0),.053,.037,seal);
    }
   }
   // Bumpers, slatted air inlets, running lights, tapered light clusters.
   V face(0,l*s,0);
   float ht=belt(l*s);
   m.box(face-Z*(-.5f*(ht+.199f))-Y*.029f*s,{w*1.433,.075,ht-.189f},painted);
   m.box(face+Z*.272f,{w*1.441,.044,.103},seal);
   m.box(face+Z*(s>0?.408f:ht-.087f),{w*(s>0?1.169f:1.31f),.048,s>0?.195f:.055f},s>0?black:red);
   for(int j:{-1,1}){
    V a(j*w*.335,l*s+.032*s,ht-.078),b(j*w*.691,l*s+.029*s,ht-.101),c(j*w*.833,(l-.122)*s,ht-.019);
    m.beam(a,b,.05,.106,s>0?tinted:red);
    m.beam(b,c,.054,.106,s>0?tinted:red);
    m.beam(a+Z*.026,b+Z*.026,.065,.043,s>0?shine:stop);
    m.beam(b+Z*.029,c+Z*.029,.066,.044,s>0?shine:stop);
    if(hi){
     m.box(c,{.061,.063,.048},amber);
     m.box({j*w*.648f,l*s,.352f},{.138,.041,.064},s>0?alloy:red);
    }
   }
   if(!hi)continue;
   plate(m,s,s>0?.433:.5,l+.039);
   if(s>0)for(int j=0;j<4;j++)m.box({0,l+.033,.34+j*.039},{.962,.012,.011},alloy);
   m.tube(face+Z*(ht-.094f),face+Y*(s*.046f)+Z*(ht-.094f),.053,shiny,9);
   for(float u:{.211f,.504f}){
    V up=sidepoint(u,.014);
    V x=V(s*(W(up.y)+.011),up.y,belt(up.y)-.098);
    m.box(x,{.026,.171,.027},shiny);
    m.beam({W(up.y)*s,up.y,.316},x,.012,.011,shade(painted,.65f));
   }
   V a=sidepoint(.787,.162f);
   m.beam(a,a+N*.21,.054,.044,seal);
   m.orb(a+N*.201+Z*.036,{.129,.067,.068},painted,9,5);
   m.orb(a+N*.201+Z*.036-Y*.037,{.116,.036,.054},tinted,8,4);
   if(ev&&s==1){
    m.box({0,-.314,h-.005},{w*1.017,rf-rb-.283,.036},rear);
   }
  }
 }
};
}
