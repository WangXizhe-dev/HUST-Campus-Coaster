#include "scenery.hpp"
void form(Mesh&m,int k,int lod){
 float stem=k<4?.09f:(k<9?.252f+(k-4)*.081f:.711f);
 float tilt=k<4?.04f:k<9?(k-3)*.116:1.19;
 float radius=k<4?.294f:k<9?.361:.252;
 float rip=k<4?.051:k<9?.128:.217;
 auto leafpoint=[&](float a,float r){
  float d=(1+.049*sinf(4*a+1)+.034*cosf(7*a))*(1-.24*expf(-fabs(a-PI)*8));
  float h=(.133+cosf(k)*.062)*r*r+rip*(sinf(5*a+.4)+.61*cosf(9*a)+.32*sinf(12*a+2))*powf(r,2.4);
  if(k>=9)h-=r*r*.93;
  V v=polar(a,r*d,h)*radius;
  V q=V(v.x*cosf(tilt)-v.z*sinf(tilt),v.y,v.x*sinf(tilt)+v.z*cosf(tilt));
  return q+Z*stem;
 };
 u32 hue=k<10?0xcccfab:0xcdb477;
 int n=lod==2?10:lod==1?21:40;
 int bands=lod==2?1:lod==1?2:4;
 int type=k<9?66:63;
 if(lod<2||k>=4){
  m.tube({.041,-.042,-.13},{0,0,stem},k<9?.009:.006,M(CLOTH,0x9c9e53),lod?4:6,0);
 }
 m.fx=fxcode(1,k<4?.12f:.58f);
 if(k<10||k>=13){
  for(int a=0;a<n;a++){
   float t=a*tau/n,v=t+tau/n;
   for(int j=0;j<bands;j++){
    float l=(float)j/bands,q=(j+1.f)/bands;
    V v0=leafpoint(t,l),v1=leafpoint(t,q),v2=leafpoint(v,q),v3=leafpoint(v,l);
    u32 col=shade(M(type,hue),.779+.228*q);
    if(j==0)m.tri(v0,v1,v2,col);
    else m.quad(v0,v1,v2,v3,col);
    if(!lod&&a%2==0){
     m.tube(v0+Z*.001,v1+Z*.001,.0018-q*.0011,M(CLOTH,0xdadc99),3,0);
    }
   }
  }
 }else if(k==10||k==11){
  V p={0,0,stem};
  V axis=unit(V(.26,.31,.98));
  V end=p+axis*.085;
  m.frustum(p,end,.013,.056,M(CLOTH,k==10?0xbc8e45:0x8d6439),lod?6:16);
  if(!lod)for(int i=0;i<12;i++)m.orb(end+polar(i*tau/12,.034,-.011*cosf(i*tau/12)-.011*sinf(i*tau/12)),V(.007),M(LEATHER,0x43271a),5,3);
 }else{
  m.frustum({0,0,stem-.03},{-.038,.016,stem+.135},.012,.0042,M(CLOTH,0xaba359),4);
 }
 m.fx=0;
}
int main(){
 Pack p("lotus");ride(0);
 vector<vector<pair<Transform,V>>> v(15);
 vector<pair<V,V>> swans;
 ifstream stream("swans.dat");float x,y,u,vv;
 while(stream>>x>>y>>u>>vv)swans.push_back({V(x,y),V(u,vv)});
 for(auto a:loadData<V>("pads.bin")){
  float f=rn();int k=f<.36?ri(0,3):f<.71?ri(4,8):f<.84?ri(9,9):f<.90?ri(10,12):ri(13,14);
  V color=rgb(k>=9?choose({0xb28957,0xbea248,0xa88c5e,0xb48847,0x866542,0xf3ce76,0xd2b867}):choose({0xb2b658,0x808f43,0x768e48,0xa39e41,0x768f51,0x638060,0x749a4c,0xa4803f,0x587650,0xb39851}));
  if(k>=10&&k<=12)color=V(.85);
  float size=rr(.57,1.17);Transform t(a.xy()+Z*(-.28+rr(-.013,.026)),rr(0,tau));
  t.x*=size;t.y*=size;t.z*=rr(.73,1.23);
  bool clear=true;
  for(auto [point,move]:swans){
   V off=a.xy()-point;float time=clamp(dot(off,move)/len2(move),-6.f,6.f);if(len(off-move*time)<1.116)clear=false;
  }
  if(!clear)continue;
  v[k].emplace_back(t,color*rr(.81,1.34));
 }
 float levels[]={0,19,67,355};
 for(int lod=0;lod<3;lod++)for(int k=0;k<v.size();k++){
  Mesh m(0,1900,lod==2?(NOCAST|NOREFL):0);
  form(m,k,lod);
  for(auto &f:v[k]){
   float delta=distRoute(f.first.p);
   if(lod==(delta<15?0:delta<55?1:2))m.instance(f.first,f.second);
  }
  if(!m.ins.size())continue;
  p.add(m);
 }
}
