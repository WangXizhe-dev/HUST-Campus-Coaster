#import <Metal/Metal.h>
#import <Foundation/Foundation.h>
#include "common.hpp"
#include "uniform.h"
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <set>
using Tex=id<MTLTexture>;
using Buf=id<MTLBuffer>;
using Cmd=id<MTLCommandBuffer>;
using Pipe=id<MTLRenderPipelineState>;
using Compute=id<MTLComputePipelineState>;
using Enc=id<MTLRenderCommandEncoder>;
using CE=id<MTLComputeCommandEncoder>;
static id<MTLDevice> device;
static id<MTLCommandQueue> queue1;
static id<MTLLibrary> lib;
static Pipe pSh,pShA,pSky,pBase,pClip,pFast,pFastClip,pWater;
static Compute cOcc,cAO,cResolve,cPack,cGlow;
static id<MTLDepthStencilState> dclose,dnear,dsky;
static Buf surfaces;
static Tex colorarray,normalarray,sky,sd[3],topDepth,skyMask,refl,reflRiver,reflDepth,beauty,depth,accum,lite,bloom,ns,ambient;
static Tex probe,probeDepth,idleCube;
Tex skyCube(int size,bool mips);
static int ss[3];
static bool showStats=false;
const MTLPixelFormat HDR=MTLPixelFormatRGBA16Float,ZF=MTLPixelFormatDepth32Float,C8=MTLPixelFormatRGBA8Unorm,NormF=MTLPixelFormatRGBA8Snorm;
int W=1280,H=720,quality=1,nS=1,sampleStep=1,first=0,last=0;
float shutter=.415f;bool pipeOut=false,flat=false,lightpass=false,saveCam=false;
V keyLight(.634f,-.798f,.637f);
float expbias=1.015f,atmo=.754f,glowGain=.787f,skyLift=1.256f;
string skyfile="sky.bin";
string outname="frame/f",scenelist,exclude;
vector<Camera> cams;
vector<int> frames;
Uniform uni={};
constexpr float Lake=-.28f;
inline Vec4 f4(V v,float f=0){return{v.x,v.y,v.z,f};}
inline V get(Vec4 v){return {v.x,v.y,v.z};}
struct Frustum{
 V p,r,u,d;
 float tx,ty,ax,ay;bool ortho;
 Frustum(View v){
  p=get(v.p);r=get(v.r);u=get(v.u);d=get(v.f);tx=v.r.w;ty=v.u.w;ortho=v.f.w>1.5;
  ax=sqrtf(1+tx*tx);ay=sqrtf(1+ty*ty);
 }
 inline bool test(V c,float rad)const{
  V m=c-p;
  if(ortho)return fabsf(dot(m,r))<=rad+tx&&fabsf(dot(m,u))<=rad+ty;
  float z=dot(m,d);return z+rad>0&&fabsf(dot(m,r))<tx*z+ax*rad&&fabsf(dot(m,u))<ty*z+ay*rad;
 }
};
// Meter-space vehicle pose sampled before any frustum, shadow or reflection pass.
vector<Vec4> vehiclePoses;
inline void carPose(Inst&m,float time){
 int k=int(m.extra.x+.1f)*549;assert(k>=0&&k+548<vehiclePoses.size());
 float at=fmodf(max(0.f,time)*4.f,548.f);
 int i=min(547,int(at));float a=at-i;
 Vec4 q=vehiclePoses[k+i],r=vehiclePoses[k+i+1];
 if(abs(q.x-r.x)+abs(q.y-r.y)>30.f){if(a<.5)r=q;else q=r;}
 m.p.v={mixf(q.x,r.x,a),mixf(q.y,r.y,a),m.p.v.z};
 V f=unit(V(mixf(q.z,r.z,a),mixf(q.w,r.w,a)));
 m.x.v=-f.perp();m.y.v=f;
 m.extra.z=(q.x-r.x)*(q.x-r.x)+(q.y-r.y)*(q.y-r.y)>.1?time*m.extra.y:0.f;
}
struct Obj{Inst m;V center;float radius;};
struct Batch{
 BatchHeader h;
 u32 page,vb,ib;
 vector<Obj> objs;
};
struct Bundle{Buf buf;size_t bytes;};
vector<Batch> batches;
vector<Bundle> buffers;
struct Drawing{u32 batch,insert,count;float z;};
struct DrawList{
 vector<Inst> instanceData;vector<Drawing> solid,cut,liquid;
 size_t polycount=0;
 Buf inst;
 void clear(){instanceData.clear();solid.clear();cut.clear();liquid.clear();polycount=0;}
 void prepare(View cam,int pass){
  clear();Frustum ft(cam);V eye=get(uni.eye.p);float lodMulti=pass==2?1.26f:pass==3?1.6f:pass==4?2.f:pass==5?1.45f:1;
  bool shadow=pass>=1&&pass<=4;bool top=pass==4,ref=pass==5;
  float maxD=pass==6?698:(quality>=2?6000:4600);
  if(pass==6)lodMulti=2.851f;
  bool water=false;
  for(u32 j=0;j<batches.size();j++){
   const Batch&b=batches[j];u32 fl=b.h.flags;
   // Use one locked representation for the primary + all shadow passes.
   // Reflection-only crowns share the same placement, orientation and tint.
   if((fl&1048576u)&&(ref||pass==6))continue;
   if((fl&2097152u)&&!(ref||pass==6))continue;
   if(shadow&&(fl&(WATER|NOCAST|TRAIN|FXONLY|DECALS)))continue;
   if(!shadow&&(fl&ONLYSHADOW))continue;
   if(ref&&(fl&(WATER|NOREFL|TRAIN|FXONLY)))continue;
   if(top&&(fl&(TRAJECTORY|ACTOR|GLASS)))continue;
   if(pass==6&&(fl&(TRAJECTORY|TRAIN|FXONLY|DECALS|ONLYSHADOW)||b.h.farD<50.f))continue;
   if((pass==2||pass==3)&&(fl&ACTOR))continue;
   if(pass==3&&b.h.farD<130.f)continue;
   if(pass==2&&b.h.farD<35.f)continue;
   u32 start=instanceData.size();float zmin=1e7;
   for(const auto &ob:b.objs){
    V c=ob.center;float r=ob.radius;
    const Inst &base=ob.m;Inst driven;
    if(base.p.f>=5.91f&&base.p.f<=6.05f){
     driven=base;carPose(driven,uni.settings.x);c=driven.p.v+Z*b.h.mid.z;
    }
    if(fl&TRAIN){c=eye;r=10;}
    if(!ft.test(c,r))continue;
    float d=max(0.f,dist(eye,c)-((fl&ACTOR)?0: max(r-12,0.f)));
    if(top)d=290;
    if(ref&&d>2100)continue;
    if(d>maxD || d*lodMulti<b.h.nearD || d*lodMulti>b.h.farD)continue;
    zmin=min(zmin,d);
    instanceData.push_back(base.p.f>=5.91f&&base.p.f<=6.05f?driven:base);
   }
   if(instanceData.size()==start)continue;
   Drawing rec={j,start,u32(instanceData.size()-start),zmin};
   if(fl&WATER)liquid.push_back(rec);
   else if(fl&ALPHA)cut.push_back(rec);
   else solid.push_back(rec);
   polycount+=b.h.ni/3*rec.count;
  }
  auto compare=[](const Drawing&a,const Drawing&b){return a.z<b.z;};
  sort(solid.begin(),solid.end(),compare);sort(cut.begin(),cut.end(),compare);
  size_t need=instanceData.size()*sizeof(Inst);
  inst=need?[device newBufferWithBytes:instanceData.data() length:need options:MTLResourceStorageModeShared]:nil;
  if(showStats)fprintf(stderr,"pass%d: opaque%zu alpha%zu water%zu inst%zu %.2fM tris\n",pass,solid.size(),cut.size(),liquid.size(),instanceData.size(),polycount*1e-6);
 }
 void draw(Enc enc,const vector<Drawing>& list,Pipe pipeline){
  if(list.empty())return;
  [enc setRenderPipelineState:pipeline];[enc setVertexBuffer:inst offset:0 atIndex:1];
  u32 page=~0u;
  for(const Drawing&d:list){
   const auto&b=batches[d.batch];
   Buf vb=buffers[b.page].buf;
   if(page!=b.page){[enc setVertexBuffer:vb offset:b.vb atIndex:0];page=b.page;}
   else [enc setVertexBufferOffset:b.vb atIndex:0];
   [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:b.h.ni indexType:MTLIndexTypeUInt32 indexBuffer:vb indexBufferOffset:b.ib instanceCount:d.count baseVertex:0 baseInstance:d.insert];
  }
 }
};
static DrawList dl[6];
void readGeometry(string path){
 auto data=loadData<unsigned char>(path);
 if(data.empty())return;
 size_t at=0;
 auto copy=[&](void*p,size_t n){assert(at+n<=data.size());memcpy(p,data.data()+at,n);at+=n;};
 size_t mem=0;
 while(at<data.size()){
  Batch b;copy(&b.h,sizeof(b.h));auto &h=b.h;b.page=u32(buffers.size());
  b.vb=at;at+=h.nv*sizeof(Vertex);b.ib=at;at+=h.ni*4;
  assert(h.instances<5000000 && h.ni<100000000&&at<=data.size());
  b.objs.resize(h.instances);
  for(auto &ob:b.objs){
   copy(&ob.m,sizeof(Inst));auto &m=ob.m;
   ob.center=m.p.v+m.x.v*h.mid.x+m.y.v*h.mid.y+m.z.v*h.mid.z;
   ob.radius=h.rad*sqrtf(max(len2(m.x.v),max(len2(m.y.v),len2(m.z.v))));
   if(h.flags&ACTOR)ob.radius+=1.+fabsf(m.extra.w);
  }
  batches.push_back(std::move(b));
 }
 Buf buf=[device newBufferWithBytes:data.data() length:data.size() options:MTLResourceStorageModeShared];
 if(!buf){fprintf(stderr,"buffer allocation failed\n");exit(7);}
 buffers.push_back({buf,data.size()});
}
bool inlist(string list,string key){return (","+list+",").find(","+key+",")!=string::npos;}
void loadWorld(){
 cams=loadData<Camera>("cams.bin");
 if(filesystem::exists("traffic.bin"))vehiclePoses=loadData<Vec4>("traffic.bin");
 if(saveCam){auto extra=loadData<Camera>("alt.bin");cams=extra;}
 vector<string> names;
 for(auto &e:filesystem::directory_iterator("bin"))if(e.path().extension()==".geom"){
  string n=e.path().stem().string();
  if(!scenelist.empty()&&!inlist(scenelist,n))continue;
  if(inlist(exclude,n))continue;
  names.push_back(e.path().string());
 }
 sort(names.begin(),names.end());
 size_t n0=0;
 for(auto n:names){readGeometry(n);n0+=buffers.back().bytes;}
 fprintf(stderr,"World loaded %.1fMB %zu batches of %zu layers\n",n0*1e-6,batches.size(),names.size());
}
static void check(id x,NSError *error=nullptr){if(!x){fprintf(stderr,"METAL: %s\n",error.localizedDescription.UTF8String);exit(5);}}
Tex tex2(MTLPixelFormat fmt,int w,int h,MTLTextureUsage usage,bool mip=false,bool cpu=false,int layers=1,int dep=1){
 auto t=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:w height:h mipmapped:mip];
 if(layers>1){t.textureType=MTLTextureType2DArray;t.arrayLength=layers;}
 if(dep>1){t.textureType=MTLTextureType3D;t.depth=dep;}
 t.storageMode=cpu?MTLStorageModeShared:MTLStorageModePrivate;t.usage=usage;
 Tex r=[device newTextureWithDescriptor:t];check(r);return r;
}
Tex loadTex(Cmd cmd,int layers,const char*pat){
 Tex r=tex2(C8,1024,1024,MTLTextureUsageShaderRead,true,true,layers);
 vector<u8>tmp(4*1024*1024);
 for(int i=0;i<layers;i++){
  char p[256];snprintf(p,sizeof(p),pat,i);
  FILE *fp=fopen(p,"rb");if(!fp)continue;
  size_t read=fread(tmp.data(),1,tmp.size(),fp);fclose(fp);
  if(read!=tmp.size()){fprintf(stderr,"texture invalid %s\n",p);exit(5);}
  [r replaceRegion:MTLRegionMake2D(0,0,1024,1024) mipmapLevel:0 slice:i withBytes:tmp.data() bytesPerRow:4096 bytesPerImage:4096*1024];
 }
 id<MTLBlitCommandEncoder> bl=[cmd blitCommandEncoder];[bl generateMipmapsForTexture:r];[bl endEncoding];return r;
}
Pipe makePipe(NSString *vs,NSString *fs,int targets){
 MTLRenderPipelineDescriptor *d=[MTLRenderPipelineDescriptor new];
 d.vertexFunction=[lib newFunctionWithName:vs];
 if(fs)d.fragmentFunction=[lib newFunctionWithName:fs];
 d.depthAttachmentPixelFormat=ZF;
 if(targets>=1)d.colorAttachments[0].pixelFormat=HDR;
 if(targets>=2)d.colorAttachments[1].pixelFormat=NormF;
 NSError *err=nil;auto p=[device newRenderPipelineStateWithDescriptor:d error:&err];check(p,err);return p;
}
Compute cs(NSString*name){
 NSError*err=nil;auto p=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];check(p,err);return p;
}
void makeShaders(){
 NSError*err=nil;
 NSString* common=[NSString stringWithContentsOfFile:@"uniform.h" encoding:NSUTF8StringEncoding error:&err];
 NSString* src=[NSString stringWithContentsOfFile:@"scene.metal" encoding:NSUTF8StringEncoding error:&err];
 src=[src stringByReplacingOccurrencesOfString:@"// HEADER" withString:common];
 MTLCompileOptions*opt=[MTLCompileOptions new];
 opt.mathMode=MTLMathModeFast;
 lib=[device newLibraryWithSource:src options:opt error:&err];
 if(err)fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);check(lib,err);
 pSh=makePipe(@"shadeVS",nil,0);pShA=makePipe(@"shadeVS",@"cutFS",0);
 pSky=makePipe(@"skyVS",@"skyFS",1);
 pBase=makePipe(@"mainVS",@"mainFS",2);
 pClip=makePipe(@"mainVS",@"alphaFS",2);
 pFast=makePipe(@"mainVS",@"refFS",1);pFastClip=makePipe(@"mainVS",@"refAlpha",1);
 pWater=makePipe(@"mainVS",@"waterFS",2);
 cOcc=cs(@"occlude");cAO=cs(@"aoPass");cResolve=cs(@"resolve");cPack=cs(@"pack");cGlow=cs(@"makeGlow");
 MTLDepthStencilDescriptor*d=[MTLDepthStencilDescriptor new];
 d.depthCompareFunction=MTLCompareFunctionLess;d.depthWriteEnabled=YES;
 dclose=[device newDepthStencilStateWithDescriptor:d];
 d.depthCompareFunction=MTLCompareFunctionGreater;dnear=[device newDepthStencilStateWithDescriptor:d];
 d.depthCompareFunction=MTLCompareFunctionAlways;d.depthWriteEnabled=NO;dsky=[device newDepthStencilStateWithDescriptor:d];
}
Pipe pSkyMain;
void initialize(){
 device=MTLCreateSystemDefaultDevice();
 if(!device){fprintf(stderr,"GPU unavailable\n");exit(5);}
 queue1=[device newCommandQueue];fprintf(stderr,"Device %s %dx%d Q%d x%d\n",device.name.UTF8String,W,H,quality,nS);
 makeShaders();pSkyMain=makePipe(@"skyVS",@"skyFS",2);
 Cmd cmd=[queue1 commandBuffer];
 colorarray=loadTex(cmd,92,"tex/c%02d.bin");
 normalarray=loadTex(cmd,38,"tex/n%02d.bin");
 int cubesize=quality>=3?448:320;
 probe=skyCube(cubesize,true);idleCube=skyCube(4,false);
 probeDepth=tex2(ZF,cubesize,cubesize,MTLTextureUsageRenderTarget);
 sky=tex2(HDR,4096,2048,MTLTextureUsageShaderRead,true,true);
 auto env=loadData<char>(skyfile.c_str());[sky replaceRegion:MTLRegionMake2D(0,0,4096,2048) mipmapLevel:0 withBytes:env.data() bytesPerRow:4096*8];
 id<MTLBlitCommandEncoder> bl=[cmd blitCommandEncoder];[bl generateMipmapsForTexture:sky];[bl endEncoding];
 auto mat=loadData<Surf>("tex/mat.bin");surfaces=[device newBufferWithBytes:mat.data() length:mat.size()*sizeof(Surf) options:MTLResourceStorageModeShared];
 [cmd commit];
 MTLTextureUsage rt=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead, rw=MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite;
 ss[0]=quality>=2?4096:(quality?2304:1536);
 ss[1]=quality>=2?5120:(quality?3072:2048);
 ss[2]=quality>=2?7168:(quality?5120:3072);
 for(int i=0;i<3;i++)sd[i]=tex2(ZF,ss[i],ss[i],rt);
 int ts=quality?6144:3072;
 topDepth=tex2(ZF,ts,ts,rt);
 skyMask=tex2(MTLPixelFormatR8Unorm,quality?1280:832,quality?896:512,rw,false,false,1,quality?32:21);
 int rwid=quality>=2?int(W*.675):int(W*.5),rhei=int(round(double(rwid)*H/W));
 refl=tex2(HDR,rwid,rhei,rt,true);reflRiver=tex2(HDR,rwid,rhei,rt,true);reflDepth=tex2(ZF,rwid,rhei,rt);
 beauty=tex2(HDR,W,H,rt);depth=tex2(ZF,W,H,rt);ns=tex2(NormF,W,H,rt);
 ambient=tex2(MTLPixelFormatR8Unorm,(W+1)/2,(H+1)/2,rw);
 accum=tex2(HDR,W,H,rw);lite=tex2(HDR,W,H,rw);
 bloom=tex2(HDR,W/4,H/4,rw,true);
 [cmd waitUntilCompleted];
 loadWorld();
 fprintf(stderr,"GPU allocation %.2fGB\n",[device currentAllocatedSize]*1e-9);
}
Camera cam(float idx){
 auto nominal=[](float idx)->Camera{
 int n=int(cams.size())-1;float x=idx;
 if(saveCam)return cams[min((int)cams.size()-1,max(0,int(roundf(idx))))];
 x=clamp(x,0.f,float(n));
 int i=max(0,min(n-1,int(x)));float b=x-i;Camera r;
 for(int k=0;k<32;k++){
  ((float*)&r)[k]=mixf(((float*)&cams[i])[k],((float*)&cams[i+1])[k],b);
 }
 r.t=idx/60;
 // Let the eye follow the stone landmark through the bank, keeping the carriage fixed.
 if (r.t>5.62 && r.t<8.43){
   float w=smooth((r.t-5.62f)/1.72f)*smooth((8.43f-r.t)/.62f);
   V look=unit(V(.15f,122.33f,12.329f)-r.pos);
   V f=unit(r.f+(look-r.f)*(.382f*w));
   r.r=unit(cross(f,r.u));r.u=unit(cross(r.r,f));r.f=f;
   r.tanfov*=1-.158f*w;
 }
 // Look during the left bend back towards the centre circle, then resume
 // following the climb. Keep continuous angular speed and preserve the train's roll.
 if(r.t>74.73f&&r.t<80.504f){
   float t=r.t,w=smooth((t-74.73f)/2.667f)*smooth((80.504f-t)/3.001f);
   float a=atan2f(r.f.y,r.f.x),u=mixf(a,-1.014f,w);
   V f=unit(V(cosf(u),sinf(u),mixf(r.f.z/max(.01f,len(r.f.xy())),-.253f,w)));
   f=unit(f+Z*(.107f*smooth((t-74.95f)/.9f)*smooth((77.11f-t)/1.15f)));
   V level=unit(r.u*(1.f-.88f*w)+Z*(.88f*w));
   r.r=unit(cross(f,level));r.u=unit(cross(r.r,f));r.f=f;
   r.tanfov*=1+.028f*w;
 }
 if(r.t>96.23f && r.t<112.24f){
  float w=smooth((r.t-96.23f)/2.276f)*smooth((112.24f-r.t)/2.86f);
  V f=unit(r.f+Z*(.084f*w)+r.r*(.111f*w*sinf((r.t-101.09f)*.817f)));
  r.r=unit(cross(f,r.u));r.u=unit(cross(r.r,f));r.f=f;
 }
 if(r.t>108.18f&&r.t<115.08f){
  // Follow the two sides on the climb. Give the portico a short lateral look,
  // then face down the road before the turning and its pair of crossings.
  float t=r.t;
  auto ease=[](float x){x=sat(x);return x*x*x*(10.f+x*(6.f*x-15.f));};
  float take=smooth((t-108.18f)/1.45f)*smooth((114.67f-t)/2.27f);
  float w=ease((t-108.8f)/3.32f)*smooth((114.34f-t)/2.579f);
  float ang=1.755f*w-.029f*smooth((t-113.14f)/1.06f)*smooth((115.08f-t)/1.11f);
  V hor=unit(r.f.xy()),f=hor*cosf(ang)+unit(cross(hor,Z))*sinf(ang);
  f=unit(f+Z*mixf(r.f.z/max(.001f,len(r.f.xy())),.079f+.045f*w,take));
  r.r=unit(cross(f,unit(r.u*(1.f-take)+Z*take)));r.u=unit(cross(r.r,f));r.f=f;
  r.tanfov*=1-.127f*smooth((t-109.32f)/1.71f)*smooth((114.26f-t)/2.24f);
 }
 // Look through the T junction at the branch toward East 9 and turn back before the crest.
 if(r.t>114.28f && r.t<117.72f){
   float w=smooth((r.t-114.28f)/1.65f)*smooth((117.72f-r.t)/1.77f);
   V f=unit(r.f+r.r*(.422f*w)-Z*(.119f*w));
   r.r=unit(cross(f,r.u));r.u=unit(cross(r.r,f));r.f=f;
 }
 if(r.t>125.98f && r.t<132.39f){
   float w=smooth((r.t-125.98f)/2.75f)*smooth((132.39f-r.t)/2.68f);
   V f=unit(r.f-Z*(.124f*w));
   r.r=unit(cross(f,r.u));r.u=unit(cross(r.r,f));r.f=f;
 }
 if(r.t>154.10f && r.t<158.673f){
   float w=smooth((r.t-154.1f)/2.32f)*smooth((158.673f-r.t)/1.973f);
   V look=unit(V(1532.33f,420.1f,16.7f)-r.pos);
   V f=unit(r.f+(look-r.f)*(.726f*w));
   r.r=unit(cross(f,unit(r.u*(1.f-.89f*w)+Z*(.89f*w))));r.u=unit(cross(r.r,f));r.f=f;
   r.tanfov*=1-.106f*w;
 }
 if(r.t>157.24f && r.t<159.93f){
   float w=smooth((r.t-157.24f)/1.107f)*smooth((159.93f-r.t)/1.59f);
   V f=unit(r.f+r.r*(.208f*w));
   r.r=unit(cross(f,r.u));r.u=unit(cross(r.r,f));r.f=f;
 }
 if(r.t>162.02f){
   float q=sat((r.t-162.02f)/6.48f);
   float w=q*q*q*(10.f+q*(6.f*q-15.f));
   V finish=unit(V(-0.9177249581f,0.3972164414f,-0.0620000000f));
   V f=unit(r.f*(1.f-w)+finish*w);
   r.r=unit(cross(f,unit(r.u*(1-w)+Z*w)));r.u=unit(cross(r.r,f));r.f=f;
   r.tanfov=mixf(r.tanfov,0.90400000f,w);// Use the same stationary eye-to-car offset at every shutter sample on the last 5s.
   V parked=(cams.back().pos-cams.back().rail)+Z*2.8f;
   if(r.t>=168.50f){
    r.pos=cams.back().pos+Z*2.8f;
    r.f=finish;r.r=unit(cross(r.f,Z));r.u=unit(cross(r.r,r.f));r.tanfov=.904f;
   }else r.pos+=(r.rail+parked-r.pos)*w;
 }
 return r;
 };
 Camera r=nominal(idx);
 if(saveCam||r.t>=168.50f)return r;
 // Filter look direction symmetrically. Never filter the rail, timing, speed or position.
 // A wider window only during the short look back into the south plaza.
 float t=r.t,extra=smooth((t-6.23f)/1.474f)*smooth((9.665f-t)/1.21f);
 float sig=.079f+.15f*extra+.073f*smooth((t-76.91f)/1.515f)*smooth((81.19f-t)/1.178f);
 sig+=.054f*smooth((t-156.44f)/1.04f)*smooth((159.93f-t)/.944f);
 float sigma=60.f*sig;
 V f=O,u=O;
 float h=0,weight=0;
 // Continuous kernel in time. Symmetric taps give no delay or segment-boundary discontinuity.
 for(int k=-16;k<=16;k++){
  float a=k*(3.19f/16.f),w=expf(-.5f*a*a);
  Camera s=nominal(idx+a*sigma);
  f+=s.f*w;u+=s.u*w;h+=w*s.tanfov;weight+=w;
 }
 float mix=smooth((168.5f-t)/.473f);
 // Keep the small sign at the bridge and the entrance led in the original framing.
 mix*=1.f-smooth((t-106.31f)/1.566f)*smooth((116.65f-t)/1.62f);
 r.f=unit(r.f+(unit(f)-r.f)*mix);
 V up=unit(r.u+(unit(u)-r.u)*mix);
 r.r=unit(cross(r.f,up));r.u=unit(cross(r.r,r.f));r.tanfov=mixf(r.tanfov,h/weight,mix);
 return r;
}
View perspective(Camera c){
 return {f4(c.pos,.065),f4(c.r,c.tanfov),f4(c.u,c.tanfov*H/W),f4(c.f,0)};
}
View ortho(V p,V r,V u,V d,float dx,float dy,float span){
 return {f4(p,span),f4(r,dx),f4(u,dy),f4(d,2)};
}
void setUni(int frame,int s){
 float sh=shutter*(1-.46f*smooth((frame/60.f-6.41f)/.72f)*smooth((8.55f-frame/60.f)/.73f));
 float delta=((s+.5f)/nS-.5f)*sh;
 Camera now=cam(frame+delta);
 uni.eye=perspective(now);uni.view=uni.eye;
 float diff=sh*.502f/nS;
 uni.prev=perspective(cam(frame+delta-diff));uni.next=perspective(cam(frame+delta+diff));
 uni.car={f4(now.rail),f4(now.rx),f4(now.rz),f4(now.ry)};
 V light=unit(keyLight);
 uni.sun=f4(light,atan2f(light.y,light.x));
 uni.resolution={float(W),float(H),1.f/W,1.f/H};
 uni.settings={now.t,now.speed,now.d,now.tilt};
 auto halton=[](int i,int b){float f=1,x=0;while(i>0){f/=b;x+=f*(i%b);i/=b;}return x;};
 uni.sample={nS<2?0.f:2.f*(halton(s+1,2)-.5f)/W,nS<2?0.f:2.f*(halton(s+1,3)-.5f)/H,float(s),float(nS)};
 uni.options={float(quality),skyLift,atmo,flat?0.f:1.f};uni.anim={Lake,now.t/cams.back().t,glowGain,expbias};
}
void dispatch(CE enc,Compute pipe,int width,int height,int z=1){
 [enc setComputePipelineState:pipe];[enc setBytes:&uni length:sizeof(uni) atIndex:0];
 [enc dispatchThreads:MTLSizeMake(width,height,z) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[enc endEncoding];
}
void setGraphics(Enc e){
 [e setVertexBytes:&uni length:sizeof(uni) atIndex:2];[e setFragmentBytes:&uni length:sizeof(uni) atIndex:0];
 [e setFragmentTexture:colorarray atIndex:0];[e setFragmentTexture:normalarray atIndex:1];[e setFragmentTexture:sky atIndex:2];
 [e setFragmentBuffer:surfaces offset:0 atIndex:1];
}
void renderShadow(Cmd cmd,int cascade){
 bool top=cascade==3;
 uni.view=top?uni.top:uni.shadow[cascade];
 Tex tex=top?topDepth:sd[cascade];
 auto &o=dl[cascade+1];o.prepare(uni.view,cascade+1);
 auto d=[MTLRenderPassDescriptor renderPassDescriptor];
 d.depthAttachment.texture=tex;d.depthAttachment.loadAction=MTLLoadActionClear;d.depthAttachment.storeAction=MTLStoreActionStore;d.depthAttachment.clearDepth=1;
 Enc e=[cmd renderCommandEncoderWithDescriptor:d];setGraphics(e);[e setDepthStencilState:dclose];
 [e setDepthBias:.15f slopeScale:.65f clamp:.00005f];
 o.draw(e,o.solid,pSh);o.draw(e,o.cut,pShA);[e endEncoding];
 if(top){
  CE ce=[cmd computeCommandEncoder];[ce setTexture:topDepth atIndex:0];[ce setTexture:skyMask atIndex:1];
  dispatch(ce,cOcc,(int)skyMask.width,(int)skyMask.height,(int)skyMask.depth);
 }
}
void setupShadows(Cmd cmd,bool force){
 if(force){uni.top=ortho({360,512,0},X,Y,-Z,1560,1140,800);renderShadow(cmd,3);}
 V l=get(uni.sun),sr=unit(cross(Z,l)),su=cross(l,sr);
 V p=get(uni.eye.p),fw=get(uni.eye.f);
 float sz[3]={51,195,954};
 for(int i=2;i>=0;i--){
  float half=sz[i],texel=2*half/ss[i];
  V center=p+fw*(i==0?17.f:(i==1?59.f:176.f));
  center=sr*(roundf(dot(center,sr)/texel)*texel)+su*(roundf(dot(center,su)/texel)*texel)+l*roundf(dot(center,l));
  if(!force){
   float d=dist(center,get(uni.shadow[i].p));
   if(i==2&&d<186)continue;
   if(i==1&&d<30)continue;
   if(i==0&&d<.075f)continue;
  }
  uni.shadow[i]=ortho(center,sr,su,-l,half,half,i==2?4600:2100);
  renderShadow(cmd,i);
 }
}
#include "envmaps.mm.inc"
void raster(Cmd cmd,bool mirror,bool isRiver=false){
 Tex mirrorTarget=isRiver?reflRiver:refl;
 uni.anim.x=isRiver?-3.96f:Lake;
 auto &o=dl[mirror?5:0];uni.view=uni.eye;
 if(mirror){
  uni.view.p.z=2*uni.anim.x-uni.view.p.z;uni.view.u.z*=-1;uni.view.r.z*=-1;uni.view.f.z*=-1;uni.view.f.w=1;
  o.prepare(uni.view,5);
 }
 auto d=[MTLRenderPassDescriptor renderPassDescriptor];
 d.colorAttachments[0].texture=mirror?mirrorTarget:beauty;
 d.colorAttachments[0].loadAction=MTLLoadActionDontCare;d.colorAttachments[0].storeAction=MTLStoreActionStore;
 if(!mirror){
  d.colorAttachments[1].texture=ns;d.colorAttachments[1].loadAction=MTLLoadActionClear;d.colorAttachments[1].storeAction=MTLStoreActionStore;
 }
 d.depthAttachment.texture=mirror?reflDepth:depth;d.depthAttachment.loadAction=MTLLoadActionClear;d.depthAttachment.storeAction=mirror?MTLStoreActionDontCare:MTLStoreActionStore;d.depthAttachment.clearDepth=0;
 Enc e=[cmd renderCommandEncoderWithDescriptor:d];setGraphics(e);
 for(int i=0;i<3;i++)[e setFragmentTexture:sd[i] atIndex:i+3];
 [e setFragmentTexture:skyMask atIndex:6];[e setFragmentTexture:quality>=3?probe:idleCube atIndex:8];
 [e setDepthStencilState:dsky];[e setRenderPipelineState:mirror?pSky:pSkyMain];[e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
 [e setDepthStencilState:dnear];
 o.draw(e,o.solid,mirror?pFast:pBase);o.draw(e,o.cut,mirror?pFastClip:pClip);
 if(!mirror){[e setFragmentTexture:refl atIndex:7];[e setFragmentTexture:reflRiver atIndex:14];o.draw(e,o.liquid,pWater);}
 [e endEncoding];
 if(mirror){auto bl=[cmd blitCommandEncoder];[bl generateMipmapsForTexture:mirrorTarget];[bl endEncoding];}
}
void finish(Cmd cmd,Buf out){
 CE e=[cmd computeCommandEncoder];
 [e setTexture:depth atIndex:0];[e setTexture:ns atIndex:1];[e setTexture:ambient atIndex:2];dispatch(e,cAO,(W+1)/2,(H+1)/2);
 e=[cmd computeCommandEncoder];[e setTexture:beauty atIndex:0];[e setTexture:ambient atIndex:1];[e setTexture:depth atIndex:2];[e setTexture:accum atIndex:3];[e setTexture:ns atIndex:4];
 dispatch(e,cResolve,W,H);
 if(out){
  e=[cmd computeCommandEncoder];[e setTexture:accum atIndex:0];[e setTexture:bloom atIndex:1];dispatch(e,cGlow,W/4,H/4);
  auto bl=[cmd blitCommandEncoder];[bl generateMipmapsForTexture:bloom];[bl endEncoding];
  e=[cmd computeCommandEncoder];[e setTexture:accum atIndex:0];[e setTexture:bloom atIndex:1];[e setTexture:depth atIndex:2];[e setBuffer:out offset:0 atIndex:1];dispatch(e,cPack,W,H);
 }
}
void completed(Cmd cmd){
 [cmd waitUntilCompleted];if(cmd.status==MTLCommandBufferStatusError){fprintf(stderr,"GPU ERROR %s\n",cmd.error.localizedDescription.UTF8String);exit(22);}
}
void writeFrame(Buf b,int idx){
 if(pipeOut){if(fwrite([b contents],1,W*H*4,stdout)!=size_t(W*H*4))exit(24);}
 else {
  char name[256];snprintf(name,sizeof(name),"%s%05d.bgra",outname.c_str(),idx);
  FILE*f=fopen(name,"wb");if(!f){perror("file");exit(19);}
  fwrite([b contents],1,W*H*4,f);fclose(f);
 }
}
void runFrames(){
 double start=clocknow();double dg=0;
 Buf out[2];for(auto&b:out)b=[device newBufferWithLength:W*H*4 options:MTLResourceStorageModeShared];
 bool one=true;int num=0;
 for(int idx:frames)@autoreleasepool{
  double tic=clocknow();Cmd cmd=[queue1 commandBuffer];
  for(int s=0;s<nS;s++){
   setUni(idx,s);
   if(s==0){setupShadows(cmd,one);if(quality>=3)surroundings(cmd);}
   dl[0].prepare(uni.eye,0);
   if(dl[0].liquid.size()){
     bool hasRiver=false,hasLake=false;
     for(auto&piece:dl[0].liquid){
      if(batches[piece.batch].h.mid.z < -2.f)hasRiver=true;else hasLake=true;
     }
     if(hasLake)raster(cmd,true);
     if(hasRiver)raster(cmd,true,true);
    }
   raster(cmd,false);
   finish(cmd,s==nS-1?out[num%2]:nil);
   if(nS>=3 && s%2==1 && s<nS-1){
    [cmd commit];completed(cmd);dg+=cmd.GPUEndTime-cmd.GPUStartTime;cmd=[queue1 commandBuffer];
   }
  }
  [cmd commit];
  if(num>0)writeFrame(out[(num-1)%2],frames[num-1]);
  completed(cmd);dg+=cmd.GPUEndTime-cmd.GPUStartTime;
  num++;
  if(num<6||num%12==0||frames.size()<100)fprintf(stderr,"Frame %05d  %d/%zu %.3fs  avg %.3fs gpu %.3fs eta %.1f min\n",idx,num,frames.size(),clocknow()-tic,(clocknow()-start)/num,dg/num,(clocknow()-start)/num*(frames.size()-num)/60);
  one=false;
 }
 if(num>0)writeFrame(out[(num-1)%2],frames.back());
 fprintf(stderr,"Done %d, elapsed %.3fs, GPU %.3fs\n",num,clocknow()-start,dg);
}
int main(int argc,char**argv){@autoreleasepool{
 for(int i=1;i<argc;i++){
  string a(argv[i]);
  if(a=="-s")nS=atoi(argv[++i]);else if(a=="-q")quality=atoi(argv[++i]);
  else if(a=="-w")W=atoi(argv[++i]);else if(a=="-h")H=atoi(argv[++i]);
  else if(a=="-p")pipeOut=true;else if(a=="-v")showStats=true;
  else if(a=="-flat")flat=true;else if(a=="-alt")saveCam=true;
  else if(a=="-o")outname=argv[++i];else if(a=="-only")scenelist=argv[++i];else if(a=="-no")exclude=argv[++i];
  else if(a=="-shutter")shutter=atof(argv[++i]);else if(a=="-exp")expbias=atof(argv[++i]);
  else if(a=="-sun"){keyLight.x=atof(argv[++i]);keyLight.y=atof(argv[++i]);keyLight.z=atof(argv[++i]);}
  else if(a=="-skylight")skyfile=argv[++i];else if(a=="-glow")glowGain=atof(argv[++i]);else if(a=="-fog")atmo=atof(argv[++i]);else if(a=="-amb")skyLift=atof(argv[++i]);
  else if(a=="-range"){first=atoi(argv[++i]);last=atoi(argv[++i]);sampleStep=atoi(argv[++i]);for(int j=first;j<last;j+=sampleStep)frames.push_back(j);}
  else if(a=="-f")frames.push_back(atoi(argv[++i]));
  else if(a=="-t")frames.push_back(int(round(atof(argv[++i])*60)));
  else {cerr<<a<<" ?\n";return 4;}
 }
 if(!frames.size())frames.push_back(0);
 initialize();runFrames();
}return 0;}
