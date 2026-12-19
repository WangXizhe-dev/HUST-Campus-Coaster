#pragma once
#include "geometry.hpp"
namespace foundations {
struct Face {
 V a,b,c;V low,high;int layer,mat;
};
map<pair<int,int>,vector<int>> ground;
constexpr float stride=9;
vector<Face>walls;
vector<string> names;
int q(float x){return floorf(x/stride);}
void collect(){
 vector<string> files;
 for(auto&entry:filesystem::directory_iterator("bin")){
  auto&path=entry.path();
  if(path.extension()!=".geom")continue;
  string k=path.stem();
  if(k=="forest"||k=="watergrove"||k=="traffic"||k=="lotus"||k=="rails"||k=="people"||k=="leaves"||k=="fauna")continue;
  files.push_back(k);
 }
 sort(files.begin(),files.end());
 for(auto&k:files){
  int layer=names.size();names.push_back(k);
  FILE*f=fopen(("bin/"+k+".geom").c_str(),"rb");BatchHeader h;
  while(fread(&h,sizeof(h),1,f)==1){
   if(h.nearD>0||(h.flags&(ONLYSHADOW|TRAIN|TERRAIN|WATER|LEAVES))){
    fseek(f,h.nv*sizeof(Vertex)+h.ni*4+h.instances*sizeof(Inst),SEEK_CUR);continue;
   }
   vector<Vertex> vv(h.nv);vector<u32> ii(h.ni);vector<Inst> ins(h.instances);
   if(fread(vv.data(),sizeof(Vertex),h.nv,f)!=h.nv||fread(ii.data(),4,h.ni,f)!=h.ni||fread(ins.data(),sizeof(Inst),h.instances,f)!=h.instances)abort();
   for(auto&in:ins){
    Transform x(in.p.v,in.x.v,in.y.v,in.z.v);
    V mid=x.at(h.mid);float rt=h.rad*max({len(x.x),len(x.y),len(x.z)})+26.f;
    bool use=false;for(int u=0;u<trk.size();u+=170)if(len2((trk[u].p-mid).xy())<rt*rt){use=true;break;}
    if(!use)continue;
    vector<V> verts;for(auto&v:vv)verts.push_back(x.at(v.p));
    for(int u=0;u<h.ni;u+=3){
     V a=verts[ii[u]],b=verts[ii[u+1]],c=verts[ii[u+2]];
     V low=vmin(vmin(a,b),c),high=vmax(vmax(a,b),c);
     if(high.z<.054||low.z>83)continue;
     int id=walls.size();
     walls.push_back({a,b,c,low,high,layer,int(vv[ii[u]].c>>24)});
     for(int i=q(low.x);i<=q(high.x);i++)for(int j=q(low.y);j<=q(high.y);j++)ground[{i,j}].push_back(id);
    }
   }
  }
  fclose(f);
 }
}
struct Hit{V point;int face=-1;float n=1;};
Hit first(V a,V b){
 Hit h={b};V vec=b-a;
 float end=1.00001f;V low=vmin(a,b),high=vmax(a,b);
 for(int i=q(low.x);i<=q(high.x);i++)for(int j=q(low.y);j<=q(high.y);j++)for(int k:ground[{i,j}]){
  auto&f=walls[k];
  if(f.low.z>high.z||f.high.z<low.z||f.low.y>high.y||f.high.y<low.y||f.low.x>high.x||f.high.x<low.x)continue;
  V e=f.b-f.a,t=f.c-f.a,x=a-f.a;
  V r=cross(vec,t);float v=dot(r,e);
  if(fabsf(v)<1.e-10)continue;
  float u=dot(r,x)/v;if(u<0||u>1)continue;
  V z=cross(x,e);float w=dot(vec,z)/v;if(w<0||w>1||u+w>1)continue;
  float l=dot(t,z)/v;
  if(l<0||l>end)continue;
  end=l;h={a+vec*l,k,fabsf(unit(cross(e,t)).z)};
 }
 return h;
}
FILE *report;
int n;
void init(){report=fopen("columns.tsv","w");collect();}
struct Pad {V p;string material;bool fine;};
Pad probe(V top,V foot,float rad){
 Hit core=first(top,foot);
 V pos=core.point;
 bool ok=core.n>.968f;
 for(int k=0;k<8&&ok;k++){
  V delta=polar(k*tau/8,rad*1.98f+.107f);
  Hit h=first(top+delta*.54f,foot+delta);
  if(abs(h.point.z-pos.z)>.286)ok=false;
  if(pos.z>.39f){
   Hit heel=first(pos+delta+Z*.46,pos+delta-Z*.452);
   if(abs(heel.point.z-pos.z)>.151||heel.n<.91)ok=false;
  }
 }
 string kind=core.face<0?"-":names[walls[core.face].layer]+"."+to_string(walls[core.face].mat);
 if(core.face>=0){
  int mat=walls[core.face].mat;
  if((mat==TURF||mat==GLASSBLUE||mat==GLASSGREEN||mat==MIRROR||mat==GLASSGREY||mat==STEEL||mat==PAINT&&kind=="athletic.33")&&pos.z>.277)ok=false;
  if(kind=="twelve.67"||kind=="gym.7"&&pos.z>.23)ok=false;
  if(pos.z>2.9&&(pos.z>top.z-1||pos.z<5.24))ok=false;
 }
 return {pos,kind,ok};
}
vector<V> bases;
Pad solve(V top,V foot,float rad,float ss){
 V ray=foot-top.xy();
 for(int j=0;j<=16;j++){
  float r=.438f*j;
  if(r>2.1&&top.z<4.2||r>3.7&&top.z<9)break;
  int tries=j==0?1:24;
  for(int n=0;n<tries;n++){
   V at=foot+polar(tau*n/tries+.53f*j,r);
   if(n||j){
    bool near=false;
    for(auto&other:bases)if(len2(at-other.xy())<2.78){near=true;break;}
    if(near||dot(at-top.xy(),ray)<len2(ray)*.381f)continue;
   }
   Pad pad=probe(top,at,rad);
   if(!pad.fine)continue;
   if(clash(top,pad.p,ss))continue;
   if(j>0&&len2((top-pad.p).xy())>powf((top.z-pad.p.z)*.49f+.85f,2))continue;
   if(j>0&&at.y<-28&&abs(at.x)<675)continue;
   bases.push_back(pad.p);
   return pad;
  }
 }
 return {foot,"skip",false};
}
void log(float ss,V p,V foot,Pad pad){
 auto pos=pad.p;
 fprintf(report,"%d %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %s %d\n",n++,ss,p.x,p.y,p.z,foot.x,foot.y,pos.x,pos.y,pos.z,pad.material.c_str(),pad.fine);
}
}
