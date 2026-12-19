#pragma once
#include "common.hpp"
u32 sr=1037;
inline u32 randomInt(){sr^=sr<<13;sr^=sr>>17;sr^=sr<<5;return sr;}
inline float rn(){return (randomInt()&0xffffff)*5.960464478e-8f;}
inline float rr(float a,float b){return a+(b-a)*rn();}
inline int ri(int a,int b){return a+(randomInt()%u32(b-a+1));}
inline float normalrnd(){return (rn()+rn()+rn()+rn()-2)*1.734f;}
inline u32 choose(initializer_list<u32> p){return *(p.begin()+ri(0,(int)p.size()-1));}
inline float sign1(){return (randomInt()&1)?1:-1;}
enum Mat{
 PLAIN=0,PLASTER=1,TILE=2,SAND=3,BRICK=4,AGED=5,WALL=6,PANEL=7,GLAZE=8,URET=9,
 GRASS=10,MUD=11,ASPH=12,ROAD=13,STONES=14,SLAB=15,PAVE=16,MARBLE=17,BRICKPAVE=18,TILES=19,
 BARK=20,BARKP=21,BARKM=22,WOOD=23,CONCRETE=24,ROOF=25,METAL=26,GOLD=27,STEEL=28,CHROME=29,
 GLASSBLUE=30,GLASSGREEN=31,GLASSGREY=32,PAINT=33,ENAMEL=34,TRACKRED=35,DARKIRON=36,LEATHER=37,HAIR=38,CLOTH=39,
 FOLI=40,FOLI2=41,FOLI3=42,FOLI4=43,FOLI5=44,FOLI6=45,FOLI7=46,FOLI8=47,MEADOW=48,BLOSSOM=49,
 SIGN=50,SIGN2=51,SIGN3=52,SIGN4=53,FLAG=54,LIGHT=55,STRIP=56,NEON=57,GLOW=58,WAVE=59,
 LEAF=60,CANOPY=61,SPRUCE=62,DRY=63,SHINGLE=64,EVEN=65,TURF=66,DIRT=67,PAINTED=68,GRATE=69,
 WATERPL=70,STRIPE=71,SEA=72,ASPHRED=73,PLASTER2=74,MESH=75,WIN=76,LAMP=77,DASH=78,GRAVEL=79,
 SCREEN=80,TINT=81,CANVAS=82,SIGN5=83,HEDGE=84,SCATTER=85,SPORT=86,MIRROR=87,LEAFPILE=88,SKIN=89,BOUGH=90
};
inline u32 M(int m,u32 color=0xffffff){return (color&0xffffff)|(u32(m)<<24);}
inline u32 fxcode(int id,float w=0,float val=0,float a=0){return u32(id)|(bt(w)<<8)|(bt(val)<<16)|(bt(a)<<24);}
struct UV{float u=0,v=0;};
struct Mesh{
 vector<Vertex> v;vector<u32> idx;vector<Inst> ins;
 float nearD=0,farD=20000;u32 flags=0;float ao=1;u32 fx=0;
 Transform t;
 Mesh(){}
 Mesh(float near,float far,u32 f=0):nearD(near),farD(far),flags(f){}
 bool identity=true;
 void set(Transform x=Transform()){t=x;identity=false;}
 void reset(){t=Transform();identity=true;ao=1;fx=0;}
 void instance(Transform T,V color=V(1),float attr=0,Vec4 ex={}){ins.emplace_back(T,color,attr,ex);}
 u32 vert(V p,V n,u32 c,float u,float vv,float o=1){
  if(!identity){p=t.at(p);n=unit(t.dir(n));}
  v.push_back({p,nmcode(n,ao*o),u,vv,c,fx});return u32(v.size()-1);
 }
 void qidx(u32 i,u32 j,u32 k,u32 l){idx.insert(idx.end(),{i,j,k,i,k,l});}
 void triidx(u32 i,u32 j,u32 k){idx.insert(idx.end(),{i,j,k});}
 void tri(V a,V b,V c,u32 m,float s=1){
  V n=unit(cross(b-a,c-a));V u=unit(b-a),d=cross(n,u);
  u32 i=vert(a,n,m,0,0);vert(b,n,m,len(b-a)/s,0);vert(c,n,m,dot(c-a,u)/s,dot(c-a,d)/s);
  triidx(i,i+1,i+2);
 }
 void quad(V a,V b,V c,V d,u32 m,float su=0,float sv=0,float u0=0,float v0=0,V n=O,float botAO=1){
  if(len2(n)<.1f)n=unit(cross(c-a,d-b));
  if(!su)su=len(b-a);
  if(!sv)sv=len(d-a);
  u32 i=vert(a,n,m,u0,v0+sv,botAO);vert(b,n,m,u0+su,v0+sv,botAO);vert(c,n,m,u0+su,v0);vert(d,n,m,u0,v0);
  qidx(i,i+1,i+2,i+3);
 }
 void rect(V p,V u,V vv,u32 m,float su=0,float sv=0,float u0=0,float v0=0){
  V a=p-.5f*(u+vv);
  quad(a,a+u,a+u+vv,a+vv,m,su,sv,u0,v0);
 }
 void obox(V p,V a,V b,V d,u32 m,int mask=63,float botAO=1){
  V x=a*.5f,y=b*.5f,z=d*.5f;
  V p0=p-x-y-z,p1=p+x-y-z,p2=p+x+y-z,p3=p-x+y-z;
  float sx=len(a),sy=len(b),sz=len(d);
  if(mask&1)quad(p0,p1,p1+d,p0+d,m,sx,sz,0,0,-unit(b),botAO);
  if(mask&2)quad(p1,p2,p2+d,p1+d,m,sy,sz,0,0,unit(a),botAO);
  if(mask&4)quad(p2,p3,p3+d,p2+d,m,sx,sz,0,0,unit(b),botAO);
  if(mask&8)quad(p3,p0,p0+d,p3+d,m,sy,sz,0,0,-unit(a),botAO);
  if(mask&16)quad(p0+d,p1+d,p2+d,p3+d,m,sx,sy,0,0,unit(d));
  if(mask&32)quad(p3,p2,p1,p0,m,sx,sy,0,0,-unit(d));
 }
 void box(V p,V dims,u32 m,int mask=63,float botAO=1){
  obox(p,{dims.x,0,0},{0,dims.y,0},{0,0,dims.z},m,mask,botAO);
 }
 void block(float x,float y,float z,float w,float d,float h,u32 mat,int mask=63,float botAO=1){box({x,y,z+h*.5f},{w,d,h},mat,mask,botAO);}
 void beam(V a,V b,float w,float h,u32 m,V up=Z,int mask=63){
  V u=unit(b-a);V v=unit(cross(up,u));if(len2(v)<.5)v=X;
  obox((a+b)*.5,(b-a),v*w,cross(u,v)*h,m,mask);
 }
 void frustum(V a,V b,float r,float r2,u32 m,int N=10,int caps=3,float us=0,float vs=0,float v0=0){
  V axis=unit(b-a);V x=unit(cross(abs(axis.z)>.94f?Y:Z,axis)),y=cross(axis,x);
  float h=len(b-a);if(!us)us=PI*(r+r2);if(!vs)vs=h;
  V slope=axis*((r-r2)/max(h,.00001f));
  u32 st=v.size();
  for(int j=0;j<=N;j++){
   float t1=j/(float)N;
   V dir=x*cosf(t1*tau)+y*sinf(t1*tau);
   V n=unit(dir+slope);
   u32 i=vert(a+dir*r,n,m,t1*us,vs+v0,.95);
   vert(b+dir*r2,n,m,t1*us,v0);
   if(j)qidx(i-2,i,i+1,i-1);
  }
  for(int k=0;k<2;k++)if(caps&(1<<k)){
   V n=k?axis:-axis;float rad=k?r2:r;
   u32 s=v.size();
   for(int j=0;j<N;j++){
    float angle=tau*((k?1.f:-1.f)*j/N);V off=x*cosf(angle)+y*sinf(angle);
    vert((k?b:a)+off*rad,n,m,rad*dot(off,x),rad*dot(off,y));
    if(j>=2)triidx(s,s+j-1,s+j);
   }
  }
 }
 void tube(V a,V b,float r,u32 m,int N=10,int caps=3){frustum(a,b,r,r,m,N,caps);}
 void pole(V base,float h,float r,u32 m,int N=12,int caps=2){tube(base,base+Z*h,r,m,N,caps);}
 void orb(V p,V size,u32 c,int ns=12,int nt=7,V x=X,V y=Y,V z=Z){
  for(int j=0;j<=nt;j++)for(int i=0;i<=ns;i++){
   float u=i/float(ns),w=j/float(nt),alf=tau*u,bet=PI*(w-.5f);
   float a=cosf(alf)*cosf(bet),b=sinf(alf)*cosf(bet),d=sinf(bet);
   V n=unit(x*(a/size.x)+y*(b/size.y)+z*(d/size.z));
   u32 k=vert(p+x*(size.x*a)+y*(size.y*b)+z*(size.z*d),n,c,u,1-w,.8f+.2f*w);
   if(i&&j)qidx(k-ns-2,k-ns-1,k,k-1);
  }
 }
 void oval(V a,V b,float r,float r2,u32 m,int n=9,int nt=6,V side=X){
  V ax=unit(b-a);V up=unit(cross(ax,side));if(len2(up)<.5f)up=Y;
  orb(.5f*(a+b),{r,r2,len(b-a)*.5f},m,n,nt,cross(up,ax),up,ax);
 }
 void ring(V center,V x,V y,float r,float thickness,u32 mat,int seg=20,int n=6,float a0=0,float arc=tau){
  V z=unit(cross(x,y));
  for(int i=0;i<=seg;i++){
   float a=a0+arc*i/seg;V out=x*cosf(a)+y*sinf(a);
   for(int j=0;j<=n;j++){
    float b=tau*j/n;V no=out*cosf(b)+z*sinf(b);
    u32 k=vert(center+out*r+no*thickness,no,mat,r*a,thickness*b);
    if(i&&j)qidx(k-n-2,k-1,k,k-n-1);
   }
  }
 }
 void curve(const vector<V>&pts,float r,u32 mat,int n=8){
  V s=X;float d=0;
  for(int i=0;i<pts.size();i++){
   V ax=unit(pts[min(i+1,(int)pts.size()-1)]-pts[max(i-1,0)]);
   if(!i)s=abs(ax.z)>.9f?X:Z;else d+=dist(pts[i],pts[i-1]);
   V b=unit(cross(ax,s));s=cross(b,ax);
   for(int j=0;j<=n;j++){
    float a=tau*j/n;V no=s*cosf(a)+b*sinf(a);
    u32 k=vert(pts[i]+no*r,no,mat,r*a,d);
    if(i&&j)qidx(k-n-2,k-n-1,k,k-1);
   }
  }
 }
};
struct Pack{
 string path;
 FILE *f;
 size_t nt=0,vs=0,fc=0,ic=0,bc=0;double start=clocknow();
 Pack(string n):path("bin/"+n+".geom"){f=fopen((path+".new").c_str(),"wb");if(!f)exit(4);}
 void add(Mesh &m,bool clear=true){
  if(m.idx.empty())return;
  V lo=V(1e8),hi=V(-1e8);
  for(auto &v:m.v){lo=vmin(lo,v.p);hi=vmax(hi,v.p);}
  V mid=(lo+hi)*.5f;
  float r2=0;for(auto &v:m.v)r2=max(r2,len2(v.p-mid));
  if(m.ins.empty())m.instance(Transform());
  BatchHeader h={u32(m.v.size()),u32(m.idx.size()),u32(m.ins.size()),m.flags,m.nearD,m.farD,mid,sqrtf(r2)};
  fwrite(&h,sizeof(h),1,f);
  fwrite(m.v.data(),sizeof(Vertex),h.nv,f);
  fwrite(m.idx.data(),4,h.ni,f);
  fwrite(m.ins.data(),sizeof(Inst),h.instances,f);
  bc++;vs+=h.nv;nt+=h.ni/3;ic+=h.instances;fc+=h.ni/3*h.instances;
  if(clear){m.v.clear();m.idx.clear();m.ins.clear();}
 }
 ~Pack(){double mb=ftell(f)*1e-6;fclose(f);rename((path+".new").c_str(),path.c_str());
  fprintf(stderr,"%s %zu batches, %zu instances, %.2fM tris/%.2fM instanced, %.1fMB (%.2fs)\n",path.c_str(),bc,ic,nt*1e-6,fc*1e-6,mb,clocknow()-start);}
};
struct Parts{
 Pack& out;
 map<tuple<int,int,int,int,int>,Mesh> list;
 Parts(Pack& f):out(f){}
 Mesh& at(V p,float d=20000,u32 flags=0,float near=0,float side=64){
  auto key=make_tuple((int)floor(p.x/side),(int)floor(p.y/side),(int)d,(int)flags,(int)near);
  Mesh &m=list[key];m.flags=flags;m.farD=d;m.nearD=near;return m;
 }
 void flush(){for(auto& it:list)out.add(it.second);list.clear();}
 ~Parts(){flush();}
};
vector<Track> trk;
inline Track ride(float d){
 if(trk.empty())trk=loadData<Track>("track.bin");
 float L=trk.back().d;
 float w=clamp(d,0.f,L)*(trk.size()-1)/L;
 int k=min(int(w),int(trk.size())-2);Track r;float a=w-k;
 for(int i=0;i<16;i++)((float*)&r)[i]=mixf(((float*)&trk[k])[i],((float*)&trk[k+1])[i],a);
 return r;
}
