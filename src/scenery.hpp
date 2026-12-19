#pragma once
#include "geometry.hpp"
inline u32 randHash(int x,int y,int seed=0){
 u32 a=0x9e3779b9*u32(x)+0x3c6ef372*u32(y)+0x5cd33b81*u32(seed+11);
 a^=a>>16;a*=0x85ebca6b;a^=a>>13;a*=0xc2b2ae35;a^=a>>16;return a;
}
inline float noise2(float x,float y,int k=0){
 int i=floorf(x),j=floorf(y);float a=smooth(x-i),b=smooth(y-j);
 return mixf(mixf(float(randHash(i,j,k)),float(randHash(i+1,j,k)),a),mixf(float(randHash(i,j+1,k)),float(randHash(i+1,j+1,k)),a),b)*(1.f/2147483648.f)-1;
}
inline float hill(float x,float y){
 if(y<941)return 0;
 static vector<float> relief=loadData<float>("dem.bin");
 float a=clamp(336.f+x/16,0.f,671.999f),b=clamp(336.f+y/16,0.f,671.999f);
 int i=int(a),j=int(b),loc=i+j*673;float t=a-i;
 return mixf(mixf(relief[loc],relief[loc+1],t),mixf(relief[loc+673],relief[loc+674],t),b-j);
}
inline float distRoute(V p,float limit=2000){
 if(trk.empty())ride(0);
 float l2=limit*limit;for(int i=0;i<trk.size();i+=130)l2=min(l2,len2(p-trk[i].p));return sqrtf(l2);
}
struct Shape{
 vector<V> pts;vector<int> ends;vector<u32> idx;V mid,lo,hi;
 void read(istream&f){
  int nv,nr,nt;f>>nv>>nr>>nt;
  if(!f||nv<1||nv>200000){cerr<<"invalid shape\n";exit(2);}
  pts.resize(nv);ends.resize(nr);idx.resize(nt);
  lo=V(1e8);hi=V(-1e8);
  for(auto&e:ends)f>>e;
  for(auto&p:pts){f>>p.x>>p.y;lo=vmin(lo,p);hi=vmax(hi,p);}
  for(auto&i:idx)f>>i;
  mid=(lo+hi)*.5f;
 }
 void floor(Mesh&m,float z,u32 mat,float density=1){
  int start=m.v.size();
  for(auto p:pts)m.vert(p+Z*z,Z,mat,p.x*density,-p.y*density);
  for(u32 t:idx)m.idx.push_back(start+t);
 }
 void edges(function<void(V,V,int)> fn){
  int start=0;
  for(int ring=0;ring<ends.size();ring++){
   int end=ends[ring];double area=0;
   for(int i=start;i<end;i++)area+=cross(pts[i]-mid,pts[(i+1==end)?start:i+1]-mid).z;
   bool flip=(area<0)^(ring!=0);
   for(int i=start;i<end;i++){
    int j=(i+1==end)?start:i+1;V a=pts[i],b=pts[j];
    if(len2(a-b)<.0001)continue;
    if(flip)swap(a,b);fn(a,b,ring);
   }
   start=end;
  }
 }
};
inline u32 signMat=M(STEEL,0x909a9d),pathMat=M(ASPH,0x626368);
inline void lamp(Mesh&m,V p,V hand,float h=6.7,bool old=false){
 V b=p+Z*h;V dir=unit(hand.xy());
 u32 body=old?M(ENAMEL,0x293d38):M(PAINT,0xd4d8d2);
 m.frustum(p,b,.087,.05,body,8,2);
 m.pole(p,.36,.158,shade(body,.65),8);
 if(old){
  m.pole(b,.15,.162,shade(body,.77),10);m.orb(b+Z*.38,{.23,.23,.27},M(LAMP,0xffedc4),10,6);
  m.frustum(b+Z*.58,b+Z*.85,.33,.043,body,10);m.pole(b+Z*.85,.11,.029,body,7);
 }else{
  V tip=b+Z*.28+dir*1.35;
  m.tube(b-Z*.18,tip,.046,body,7,0);
  m.tube(b-Z*.86,tip-dir*.18,.023,body,6,0);
  m.orb(tip,{.516,.185,.111},M(ENAMEL,0xc0c8cc),10,5,dir,dir.perp(),Z);
  m.orb(tip-Z*.069,{.393,.152,.048},M(LAMP,0xf6e8cd),9,4,dir,dir.perp(),Z);
 }
}
void roadstrips(Mesh&m,V a,V b,float w,float h,u32 mat,float step,float piece){
 float l=dist(a,b);V u=unit(b-a),v=u.perp();
 for(float d=.15;d<l-.2;d+=step){
  float length=min(piece,l-d);
  m.rect(a+u*(d+length*.5)+Z*h,u*length,v*w,mat);
 }
}
void kerb(Mesh &m,V a,V b,float r,float ht,u32 color){
 m.beam(a+Z*(ht*.5f),b+Z*(ht*.5f),r,ht,color,Z,23);
}
