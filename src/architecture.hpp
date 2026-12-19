#pragma once
#include "scenery.hpp"
map<string,vector<Shape>> letters;
void lettering(Mesh&m,string id,V center,float w,float h,float depth,u32 color,V ax=X,V up=Z,u32 edge=0){
 if(!letters.size()){
  for(auto filename:{"lettering.txt","inscriptions.txt"}){ifstream fin(filename);string k;int n;
  while(fin>>k>>n){auto&a=letters[k];a.resize(n);for(auto&s:a)s.read(fin);}}
 }
 auto& list=letters.at(id);V front=cross(ax,up);
 if(!edge)edge=shade(color,.62);
 for(const auto&s:list){
  int start=m.v.size();
  auto point=[&](V p,float d){return center+ax*(p.x*w)+up*(p.y*h)+front*d;};
  for(auto p:s.pts)m.vert(point(p,depth),front,color,p.x*w,-p.y*h);
  for(u32 t:s.idx)m.idx.push_back(start+t);
  if(depth<.0001f)continue;
  int k=0;
  for(int ring=0;ring<s.ends.size();ring++){
   int e=s.ends[ring];int s0=k;
   for(;k<e;k++){
    V a=s.pts[k],b=s.pts[(k+1==e)?s0:k+1];
    m.quad(point(a,0),point(b,0),point(b,depth),point(a,depth),edge);
   }
  }
 }
}
struct Trio{
 Mesh &b,&m,&d;
 Trio(Parts&parts,V p,float mid=600,float near=175):b(parts.at(p)),m(parts.at(p,mid)),d(parts.at(p,near)){}
 void set(Transform t){b.set(t);m.set(t);d.set(t);}
 void reset(){b.reset();m.reset();d.reset();}
};
const u32 frw=M(PAINT,0xd9d9d2), frg=M(STEEL,0x90989b),frb=M(METAL,0x2a3940), darkM=M(PAINT,0x333d40);
u32 glass(int variant=0){
 u32 c=variant==1?M(GLASSGREEN,0x3c6464):variant==2?M(GLASSGREY,0x222c30):variant==3?M(GLASSBLUE,0x406682):M(GLASSBLUE,0x374954);
 return shade(c,rr(.69,1.15));
}
void aircon(Mesh&m,V p,Mesh*detail=nullptr,float k=1){
 u32 enamel=M(PAINT,choose({0xdfd6c7,0xe0dccf,0xcac7bb,0xdcd8c6,0xc0bcb3})),grate=M(METAL,0x414d4c);
 m.box(p,{k*.94f,k*.392f,k*.683f},enamel);
 V q=p+V(-.136,-.204,0)*k;
 m.tube(q,q-Y*.014f,.274f*k,grate,12,2);
 if(!detail)return;
 Mesh&d=*detail;
 d.ring(q-Y*.025,X,Z,k*.214f,.014*k,M(PAINT,0xa0a5a2),19,5);
 for(int j=-5;j<=5;j++){
  float a=j*.045f;
  d.box(q+V(0,-.023,a)*k,{sqrtf(.273*.273-a*a)*2*k,.01f,.012f},M(PAINT,0xb8b9ae));
 }
 d.box(q-Y*.031,{.03f,.013f,.535f*k},enamel);
 d.box(p+V(.29f,-.2,.15)*k,{.168*k,.017f,.046f*k},M(PAINT,0x2c6272));
 for(float s:{-1.f,1.f}){
  d.box(p+V(s*.33,.0,-.36)*k,{.053f,.455f*k,.055f},grate);
  d.beam(p+V(s*.33,-.126,-.384)*k,p+V(s*.33,.21,-.621)*k,.037,.038,grate);
 }
}
// Clipped azalea and privet hedges with irregular leaf silhouettes.
void hedge(Parts&out,V pos,V size,u32 tint=0x415727,float angle=0,float density=1){
 Mesh& core=out.at(pos,1000);
 Mesh& cut=out.at(pos,245,ALPHA|LEAVES);
 Transform t(pos,angle);core.set(t);cut.set(t);
 core.box(O,size-V(.105),shade(M(TURF,tint),.63f),31,.58f);
 auto face=[&](V n,V u,V v,float a,float b,float d){
  for(float x=-.5f*a+.07f;x<a*.5f;x+=.146f/density)for(float y=-.5f*b+.043f;y<b*.5f;y+=.135f/density){
   V p=n*(.5*d+rr(-.061,.041))+u*(x+rr(-.067,.067))+v*(y+rr(-.064,.064));
   V ax=unit(u+n*rr(-.92,.92));V ay=unit(v+n*rr(-.89,.89)+u*rr(-.6,.6));
   u32 col=shade(M(FOLI,tint),rr(.65,1.315)*(.8+.32*p.z/size.z+.12*n.z));
   float sz=rr(.34,.57);
   cut.rect(p,ax*sz,ay*sz,col,1,1);
  }
 };
 face(Z,X,Y,size.x,size.y,size.z);
 for(int s:{-1,1}){
  face(Y*s,-X*s,Z,size.x,size.z,size.y);face(X*s,Y*s,Z,size.y,size.z,size.x);
 }
 core.reset();cut.reset();
}
void pane(Trio&t,V p,float w,float h,int cols,int rows,u32 col,int mode=0,float wd=.055f,int transom=0){
 auto&m=t.m;auto&d=t.d;
 t.b.box(p-Y*.033,{w+.16f,.084f,h+.143f},shade(col,.62f),31,.9f);
 u32 glazing=glass(mode);
 bool blinds=mode!=2&&rn()<.27;
 m.rect(p-Y*.088,X*w,Z*h,glazing);
 for(int j=0;j<=cols;j++){
  float x=w*(float(j)/cols-.5f);
  m.box(p+V(x,-.115,0),{j==0||j==cols?wd*1.51f:wd,.093f,h+.05f},col);
  if(j<cols){
   V a=p+V(x+.5f*w/cols,-.092f,0);
   if(blinds||rn()<.105f){
    float h1=h*rr(.1,.88);
    d.rect(a+Z*(h-h1)*.5f,X*(w/cols-.032f),Z*h1,M(PAINT,choose({0x788f90,0x697e83,0xb8bdb6,0x989990,0x839aa1})));
   }else if(rn()<.124)d.rect(a,X*(w/cols-.032f),Z*h,shade(glazing,.35f));
  }
 }
 for(int j=0;j<=rows;j++){
  float v=transom&&j==rows-1&&rows==2?.748f:float(j)/rows;
  m.box(p+V(0,-.11,h*(v-.5f)),{w+.053f,.11f,wd},col);
 }
}
void handrail(Mesh&m,V a,V b,float h=.95f,float step=1.38f,u32 col=M(STEEL,0xb6baba),int mid=2){
 int n=max(1,int(ceilf(dist(a,b)/step)));
 for(int i=0;i<=n;i++)m.pole(mixv(a,b,float(i)/n),h,.028f,col,7);
 m.tube(a+Z*h,b+Z*h,.042f,col,9,3);
 for(int j=1;j<=mid;j++)m.tube(a+Z*(j*h/(mid+1)),b+Z*(j*h/(mid+1)),.014,col,6,0);
}
// Mid-century, narrow projecting window surrounds. Local front is -Y.
struct Wing{
 V mid;float w,d;int floors,nsides; float level;u32 wall,bands;bool doubleBay=false;float podium=.46;
 Wing(V center,float width,float depth,int n,int cols,float spacing,u32 plaster,u32 trim):mid(center),w(width),d(depth),floors(n),nsides(cols),level(spacing),wall(plaster),bands(trim){}
 float top()const{return podium+floors*level;}
 void make(Parts&o,int sideMask=15,int special=0,float prob=.28f,float rot=0){
  const float ht=top();Transform g(mid,rot);
  Trio t(o,mid,869,260);auto&b=t.b;auto&m=t.m;auto&d0=t.d;
  t.set(g);
  u32 roof=M(CONCRETE,0x797974),drip=M(PAINT,0x74716b);
  b.block(0,0,-.12,w,d,ht+.251,wall,31,.76f);
  m.block(0,0,-.09,w+.21,d+.21,podium+.33,M(EVEN,0x817971));
  m.block(0,0,podium+.224,w+.29,d+.29,.11,bands);
  b.block(0,0,ht+.105,w+.47,d+.47,.327,shade(bands,.76));
  b.block(0,0,ht+.42,w+1.38,d+1.38,.396,bands);
  b.block(0,0,ht+.81,w+1.76,d+1.76,.155,drip);
  b.block(0,0,ht+.94,w-.139,d-.13,.065,roof);
  for(int u:{-1,1}){
   m.block(u*(w*.5f-.173),0,ht+1,.286,d,.35,bands);
   m.block(0,u*(d*.5f-.172),ht+1,w-.45,.27,.35,bands);
  }
  for(float x=-w*.5f+3.f;x<w*.5f-.43;x+=5.6){
   d0.box({x,0,ht+1.016},{.038f,d-.63,.03},drip);
  }
  for(float y=-d*.5f+2.7f;y<d*.5f-.2f;y+=4.51f)d0.box({0,y,ht+1.02},{w-.64,.056,.036},drip);
  for(int L=0;L<4;L++){
   if(!(sideMask&(1<<L)))continue;
   float width=L%2?d:w, depth=L%2?w:d;
   int count=L%2?max(2,int(width/3.5f)):nsides;
   float ang=L*PI*.5f;
   t.set(g.then(Transform(polar(ang-PI*.5f,depth*.5f),ang)));
   bool main=special==1&&L%2==0;
   if(main)count=9;
   float run=main?width-12.12f:width-1.65f, span=run/count;
   float sill=level*.226f;
   m.block(0,-.106,ht-.33,width+.38,.51,.201,bands);
   if(floors>4)m.block(0,-.088,ht-level+.018,width+.48,.514,.235,bands);
   auto windows=[&](float x,float thick,int j,int k,bool edge){
    float z=k*level+podium;
    if(main&&k==0&&abs(x)<10.2)return;
    float vel=level*.554f;
    V center(x,-.024,z+sill+.5f*vel);
    u32 col=choose({M(PAINT,0xbabcd0),M(PAINT,0xd3d2cf),M(PAINT,0x8c928e),M(PAINT,0x474d50)});
    if(special==1&&j%5==1)col=M(PAINT,0xc7c9c4);
    pane(t,center,thick,vel,edge?2:thick>2.22?3:2,2,col,main?1:0,.06,1);
    m.block(x,-.18,z+sill-.128,thick+.233,.419,.128,bands);
    if(!edge&&k>0&&rn()<prob){
     V q(x+min(.57f,thick*.31f)*(j%2?1.f:-1.f),-.242f,z+sill-.555f+rr(-.29,.134));
     aircon(m,q,&d0,.93);
     if(rn()<.31f)d0.curve({q-X*.432,q-X*.59+Z*.19,q-X*.62+Z*.87,q-X*.69+Z*.975+Y*.183},.027,frw,5);
    }
    if(k<=1&&rn()<.37f){
     for(int in=0;in<9;in++)d0.box(center+V(thick*(in-4)/9,-.155,0),{.026,.047,vel},frb);
    }
   };
   for(int j=0;j<count;j++){
    float x=(j+.5f)*span-.5f*run;
    for(int k=0;k<floors;k++){
     if(doubleBay&&L%2==0){
      windows(x-span*.198f,span*.315f,2*j,k,false);windows(x+span*.198f,span*.315f,2*j+1,k,false);
     }else windows(x,min(2.35f,span*.644f),j,k,false);
    }
    if(j%3==2){
     float xp=x+span*.41;
     m.pole({xp,-.17,.21},ht-.5,.061,M(PAINT,0x8d8d85),7);
     for(float z=1;z<ht-.6;z+=2.9f)d0.pole({xp,-.17,z},.057,.074,drip,7);
    }
   }
   if(main)for(int a:{-1,1}){
    float x=.5f*run+3.02f;
    for(int k=0;k<floors;k++)windows(x*a,1.631,k,k,true);
    m.block(a*(width*.5f-1),-.148,.23,2.28,.364,ht-.6,bands);
    m.block(a*(run*.5f+.79),-.145,.23,1.931,.354,ht-.6,bands);

   }
   if(special||L%2==0)for(int j=0;j<=count;j++){
    float x=run*(float(j)/count-.5f),wid=main?.972f:.606f;
    if(main&&(j==0||j==count))continue;
    m.block(x,-.148,.18,wid,.431,ht-.57,bands,31,.77);
    d0.block(x,-.296,.27,wid-.138,.22,ht-.766,shade(bands,1.03));
    m.block(x,-.243,ht-.488,wid+.12,.522,.262,bands);
    m.block(x,-.221,.314,wid+.176,.48,.48,bands);
    if(main&&j%2)aircon(m,{x,-.559f,ht-level+.934},&d0,.96);
   }
  }
  t.reset();
 }
};
