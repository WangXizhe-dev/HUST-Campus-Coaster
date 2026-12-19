#include <metal_stdlib>
using namespace metal;
// HEADER
constexpr sampler rpt(coord::normalized, address::repeat,filter::linear,mip_filter::linear);
constexpr sampler aniso(coord::normalized,address::repeat,filter::linear,mip_filter::linear,max_anisotropy(4));
constexpr sampler lin(coord::normalized,address::clamp_to_edge,filter::linear,mip_filter::linear);
constexpr sampler pt(coord::normalized,address::clamp_to_edge,filter::nearest);
constexpr sampler cmp(coord::normalized,address::clamp_to_edge,filter::linear,compare_func::less_equal);
constant float T=6.28318530718f;
struct Vert{
 packed_float3 p;uchar4 n;float2 uv;uint color;uchar4 fx;
};
struct Item{float4 x,y,z,p,extra;};
struct Vary{
 float4 clip[[position]];
 float3 wp;
 half3 n;
 float2 uv;
 half4 col;
 uint m[[flat]];
 half extra;
};
struct Out {half4 rgb[[color(0)]];half4 ns[[color(1)]];};
float sq(float a){return a*a;}
float h1(float x){return fract(sin(x*713.145f)*4731.155f);}
float hash2(float2 x){
 float3 p=fract(float3(x.xyx)*float3(.1031,.1030,.0973));
 p+=dot(p,p.yzx+33.33f);return fract((p.x+p.y)*p.z);
}
float3 safe(float3 v){return v*rsqrt(max(1.e-12f,dot(v,v)));}
float3 rot(float3 v,float3 axis,float a){return v*cos(a)+cross(axis,v)*sin(a)+axis*dot(axis,v)*(1.f-cos(a));}
float3 screenXY(float3 p,constant View& cam){
 float3 r=p-cam.p.xyz;
 return float3(dot(r,cam.r.xyz)/cam.r.w,dot(r,cam.u.xyz)/cam.u.w,dot(r,cam.f.xyz));
}
float2 uvScreen(float3 p,constant View& v){
 float3 c=screenXY(p,v);return float2(.5f,-.5f)*c.xy/max(c.z,.035f)+.5f;
}
float3 unproject(float2 uv,constant View&v){
 float2 p=(uv-.5f)*float2(2,-2);
 return v.f.xyz+v.r.xyz*(p.x*v.r.w)+v.u.xyz*(p.y*v.u.w);
}
inline Vary animate(Vert attrib, Item I,constant Uniform& c,bool sh){
 Vary o;
 float3 p=float3(attrib.p),n=float3(attrib.n.xyz)*(2.f/255.f)-1.f;
 float3 x=I.x.xyz,y=I.y.xyz,z=I.z.xyz,t=I.p.xyz;
 float time=c.settings.x;
 uint fx=attrib.fx.x;float3 val=float3(attrib.fx.yzw)/255.f;
 float3 tint=float3(I.x.w,I.y.w,I.z.w);
 float inst=I.p.w;
 float3 w=t+x*p.x+y*p.y+z*p.z;
 uint mat=attrib.color>>24;
 if(inst>1.5f){
  if(inst<2.5f){
   // Native local time along the open ride.
   bool cycling=inst>2.16f,running=inst<1.91f;
   float dt=time-I.extra.x;

   dt=clamp(dt,-I.extra.z,I.extra.z);
   float pace=I.extra.y;
   float path=dt*pace;
   float phase=path/(running?2.185f:cycling?4.86f:1.369f)+I.extra.x*.4679f+dot(t.xy,float2(.831f,.383f));
   float step=fract(phase);
   float moving=smoothstep(.01f,.62f,I.extra.z-abs(dt));
   float bob=cycling?0.f:(running?-.032f-.067f*cos(T*(step-.124f)*2.f):-.043f-.031f*cos(2.f*T*step));
   bob*=moving;t+=y*path;
   if(fx>=21&&fx<=28){
    bool plus=(fx&1u)!=0;
    float j=fract(step+(plus?0.f:.5f));
    if(fx<=26){
     // Two-link inverse kinematics keeps a planted foot at road level or on its pedal.
     float stance=running?.283f:.512f;
     float lift=saturate((j-stance)/(1.f-stance));
     float reach=running?.311f:.349f;
     float stride=(j<stance?1.f-2.f*j/stance:2.f*smoothstep(0.f,1.f,lift)-1.f);
     float2 ankle=float2(reach*stride,.093f+sin(lift*3.141593f)*(running?.308f:.116f));
     float2 hip=float2(0,.934f+bob);
     float footTilt=(running?.59f:.22f)*sin(lift*T)*sin(lift*3.14159f);
     if(cycling){
      ankle=float2(-.057f,.397f)+float2(cos(j*T),-sin(j*T))*.151f;
      hip=float2(-.155f,.988f);footTilt=-.046f+.063f*sin(j*T);
     }
     if(!cycling){ankle=mix(float2((plus?.063f:-.063f),.093f),ankle,moving);footTilt*=moving;}
     float2 leg=ankle-hip;
     float distance=clamp(length(leg),.097f,.84f);
     float2 axis=normalize(leg);
     float len1=.43f,len2=.411f;
     float proj=(sq(len1)-sq(len2)+sq(distance))/(2.f*distance);
     float2 knee=hip+axis*proj+float2(-axis.y,axis.x)*sqrt(max(.0001f,sq(len1)-sq(proj)));
     float2 seg=fx<=22?knee-hip:ankle-knee;
     float angle=fx>=25?footTilt:atan2(seg.x,-seg.y);
     float pivot=fx<=22?.934f:fx<=24?.504f:.093f;
     float2 pos=fx<=22?hip:fx<=24?knee:ankle;
     p.z-=pivot;p=rot(p,float3(1,0,0),angle);p.yz+=pos;
     n=rot(n,float3(1,0,0),angle);
    }else{
     float angle=-cos(T*j)*(running?.80f:.464f)*val.x*moving;
     p.z-=1.414f;p=rot(p,float3(1,0,0),angle);p.z+=1.414f+bob;
     n=rot(n,float3(1,0,0),angle);
    }
   }else if(fx==29||fx==30){
    float angle=-path/.337f;
    float3 hub=float3(0,fx==29?.54f:-.54f,.34f);
    p=hub+rot(p-hub,float3(1,0,0),angle);
    n=rot(n,float3(1,0,0),angle);
   }else if(fx==32){
    float3 hub=float3(0,.019f,.302f);
    p=hub+rot(p-hub,float3(1,0,0),-step*T);
    n=rot(n,float3(1,0,0),-step*T);
   }else p.z+=bob;
   w=t+x*p.x+y*p.y+z*p.z;
  }else if(inst<3.5f){
   float dt=clamp(time-I.extra.x,-I.extra.z,I.extra.z);
   t+=y*(I.extra.y*dt);t.z+=.14f*sin(dt*1.78f+I.extra.x);
   if(length(y)>.5f){
    t.z+=1.12f*dt*dt;
    float a=atan2(2.24f*dt,7.73f);
    y=rot(y,normalize(x),a);z=rot(z,normalize(x),a);
   }
   float weight=1.f-smoothstep(6.36f,6.9f,abs(dt));
   p*=weight;
   if(fx==31){
    float frequency=length(y)<.4f?35.4f:17.42f;
    float a=sin(time*frequency+I.extra.x*9.26f-val.y*.77f)*.713f+.04f;
    a*=.74f+.274f*sin(time*1.83f+I.extra.x*4.98f);
    float angle=a*sign(p.x)*val.x;
    p=rot(p,float3(0,1,0),angle);n=rot(n,float3(0,1,0),angle);
   }
   w=t+x*p.x+y*p.y+z*p.z;
  }else if(inst<4.5f){
   float dt=time-I.extra.x;
   float a=dt*1.55f+I.extra.z;
   p=rot(rot(p,float3(0,1,0),a),float3(1,0,0),a*1.72f);
   n=rot(rot(n,float3(0,1,0),a),float3(1,0,0),a*1.72f);
   w=t+x*p.x+y*p.y+z*p.z+float3(cos(a)*.64f+.26f*dt,sin(a*1.4f)*.38f,-dt*.77f);
   if(abs(dt)>9.f||w.z<.1f)w.z=-15;
  }else if(inst<5.5f){
   x=c.car.r.xyz;y=c.car.f.xyz;z=c.car.u.xyz;
   w=c.car.p.xyz+x*p.x+y*p.y+z*p.z;
  }else if(inst<6.4f){
   if(mat!=34u)tint=1.f;
   if(fx>=41&&fx<=42){
    float angle=-I.extra.z;
    float3 center=float3(0.f,(fx==41?1.f:-1.f)*3.6f*val.x,val.y*.6f);
    p=center+rot(p-center,float3(1,0,0),angle);
    n=rot(n,float3(1,0,0),angle);w=t+x*p.x+y*p.y+z*p.z;
   }
  }else if(inst<7.5f){
   float dt=clamp(time-I.extra.x,-I.extra.z,I.extra.z);
   float drift=sin(time*2.67f+t.x*2.04f);
   t+=y*(I.extra.y*dt)+z*.017f*drift;
   p=rot(p,float3(1,0,0),.03f*drift);
   w=t+x*p.x+y*p.y+z*p.z;
  }else if(inst<8.5f){
   float dt=clamp(time-I.extra.x,-1.73f,2.068f);
   float travel=dt>0.f?dt*(12.37f-1.082f*dt):dt*3.61f;
   t.xy+=dt<0.f?float2(.46f,-.88f)*travel:float2(-.444f,.896f)*travel;
   float jump=dt;
   float vz=4.18f;
   for(int k=0;k<4;k++){
    if(jump>vz/4.9f){jump-=vz/4.9f;vz*=.634f;}else break;
   }
   t.z+=max(0.f,jump*(vz-4.905f*jump));
   w=t+rot(p,float3(.903f,.43f,0.f),-travel/.111f);
  }
 }
 if(fx==1){
  float a=dot(w.xy,float2(.91f,.64f))+w.z*.7f+time*1.92f+inst*5;
  float f=(sin(a)+.47f*sin(a*2.7f))*val.x;
  // Retain the breeze, avoid large high-frequency movement of distant alpha cards.
  w+=float3(f*.033f,f*.023f,f*.012f);
 }else if(fx==2){
  float a=val.x*12.-6.*time;
  float phi=4.*val.y+val.x*4.+time*2.;
  w+=val.x*float3(.03f*sin(phi*1.6f),.21f*sin(a)+.051f*sin(phi*2.7f),.085f*cos(a)+.03f*sin(phi));
  n.y+=cos(a)*.6f;
 }else if(fx==3){
  w.z+=.008f*sin(time*2.9f+dot(w.xy,float2(.52,-.72)));
 }
 float3 wn=safe(x*n.x/max(dot(x,x),.000001f)+y*n.y/max(dot(y,y),.000001f)+z*n.z/max(dot(z,z),.000001f));
 float3 tcam=screenXY(w,c.view);
 if(sh)o.clip=float4(tcam.xy,tcam.z/c.view.p.w+.5f,1);
 else o.clip=float4(tcam.xy+c.sample.xy*tcam.z,c.view.p.w,tcam.z);
 o.wp=w;o.n=half3(wn);o.uv=attrib.uv;o.m=mat;o.extra=half(inst);
 uint cc=attrib.color;
 o.col=half4(half3(float3((cc>>16)&255u,(cc>>8)&255u,cc&255u)*(1.f/255.f)*tint),half(attrib.n.w)*(1.h/255.h));
 return o;
}
#define VARGS const device Vert *v[[buffer(0)]],const device Item *ins[[buffer(1)]],constant Uniform& c[[buffer(2)]],uint id[[vertex_id]],uint inst[[instance_id]]
vertex Vary mainVS(VARGS){return animate(v[id],ins[inst],c,false);}
vertex Vary shadeVS(VARGS){return animate(v[id],ins[inst],c,true);}
struct SkyV {float4 clip[[position]];float2 uv;};
vertex SkyV skyVS(uint id[[vertex_id]]){
 float2 uv=float2(float((id<<1u)&2u),float(id&2u));
 return {float4(uv*float2(2,-2)+float2(-1,1),0,1),uv};
}
float3 skycol(float3 d,texture2d<half> sky,constant Uniform&c,float mip){
 float u=.6007f+(atan2(d.y,d.x)-c.sun.w)/T;
 float v=.5f-asin(clamp(d.z,-.12f,.99999f))*(2.f/T);
 float3 rad=float3(sky.sample(rpt,float2(u,v),level(mip)).rgb);
 float h=pow(saturate(1.-abs(d.z)),3.f);
 float sun=saturate(dot(d,c.sun.xyz));
 rad=min(rad,float3(18))*float3(.799,.822,.882);
 rad=mix(rad,float3(.651,.703,.772),.037f+h*.107f);
 rad+=float3(1.0,.807,.58)*(.119f*pow(sun,9.f)+.43f*pow(sun,168.f)+3.f*pow(sun,1634.f));
 rad=mix(rad,float3(.681f,.777f,.897f)+float3(.353,.214,.123)*pow(sun,4.f),smoothstep(.085f,-.115f,d.z));
 return rad;
}
fragment half4 skyFS(SkyV i[[stage_in]],constant Uniform&c[[buffer(0)]],texture2d<half> sky[[texture(2)]]){
 float3 ray=normalize(unproject(i.uv,c.view));
 return half4(half3(skycol(ray,sky,c,.38f)),half(590));
}
float3 shadowCoord(float3 w,constant View& v){
 float3 a=screenXY(w,v);return float3(a.xy*float2(.5,-.5)+.5,a.z/v.p.w+.5);
}
inline float pcf(depth2d<float> d,float3 p,float bias,float spread){
 float s=spread/d.get_width(),z=p.z-bias;
 return .25f*(d.sample_compare(cmp,p.xy+s*float2(.23,.82),z)+d.sample_compare(cmp,p.xy+s*float2(-.82,.23),z)+d.sample_compare(cmp,p.xy+s*float2(-.23,-.82),z)+d.sample_compare(cmp,p.xy+s*float2(.82,-.23),z));
}
float edgeFade(float3 p){return saturate((max(abs(p.x-.5f),abs(p.y-.5f))-.405f)*12.f);}
float shadowTerm(float3 w,float3 n,float cosS,depth2d<float> s0,depth2d<float>s1,depth2d<float>s2,constant Uniform&c){
 float slope=sqrt(max(0.f,1.f-cosS*cosS));
 float3 p=shadowCoord(w+n*slope*(135.f/s0.get_width()),c.shadow[0]);
 float fade0=edgeFade(p);
 float a=0;
 if(fade0<1.f)a=pcf(s0,p,(.012f+.017f*slope)/c.shadow[0].p.w,1.22f);
 if(fade0<.0001f)return a;
 float3 q=shadowCoord(w+n*slope*(426.f/s1.get_width()),c.shadow[1]);
 float mix1=edgeFade(q),b=0.f;
 if(mix1<1)b=pcf(s1,q,(.045f+.058f*slope)/c.shadow[1].p.w,1.12f);
 if(mix1<.0001f)return mix(a,b,fade0);
 float3 k=shadowCoord(w+n*slope*(2030.f/s2.get_width()),c.shadow[2]);
 float d=mix(s2.sample_compare(cmp,k.xy,k.z-(.13f+.19f*slope)/c.shadow[2].p.w),.72f,edgeFade(k));
 return mix(a,mix(b,d,mix1),fade0);
}
kernel void occlude(constant Uniform&c[[buffer(0)]],depth2d<float> top[[texture(0)]],texture3d<half,access::write> mask[[texture(1)]],uint3 gid[[thread_position_in_grid]]){
 float3 dim=float3(mask.get_width(),mask.get_height(),mask.get_depth());
 float3 uv=(float3(gid)+.5f)/dim;
 float z=uv.z*uv.z*128.f;
 float a=0.f;
 for(int k=0;k<16;k++){
  float t=float(k)*2.399963f;
  float r=3.f+pow((k+.49f)/16.f,1.73f)*43.f;
  float2 q=uv.xy+r*float2(cos(t),sin(t))/(2.f*float2(c.top.r.w,c.top.u.w));
  float h=(.5f-top.sample(pt,q))*c.top.p.w-z;
  a+=saturate((h-.7f)/sqrt(h*h+r*r))*mix(1.2f,.74f,float(k)/16);
 }
 float occ=clamp(1.f-a/16.f*.885f,.20f,1.f);
 mask.write(half4(occ),gid);
}
inline float ambientSky(float3 w,texture3d<half>skyAO,constant Uniform&c){
 float2 h=shadowCoord(w,c.top).xy;
 float z=sqrt(saturate((w.z+.6f)/128.f));
 return float(skyAO.sample(lin,float3(h,z),level(0)).r);
}
inline float alphaRef(uint m,float w){
 if(m==75||m==69)return .24f;
 if(m>=50u&&m<=54u||m==83)return .45f;
 return mix(.37,.26,saturate(w/90));
}
fragment void cutFS(Vary i[[stage_in]],texture2d_array<half> tex[[texture(0)]]){
 half a=tex.sample(rpt,i.uv,i.m,bias(.11f)).a;
 if(a<.37h)discard_fragment();
}
float3 atmosphere(float3 src,float3 dir,float d,float z,constant Uniform& c){
 float s=pow(saturate(dot(dir,c.sun.xyz)),5.f);
 float3 fog=float3(.584,.654,.747)+float3(.415,.294,.13)*s;
 float strength=.000793f*c.options.z*(.829f+.212f*exp(-max(0.f,z)*.015f));
 strength*=mix(.37f,1.035f,smoothstep(60.f,649.f,d))+.228f*smoothstep(1100.f,2400.f,d);
 float3 falloff=float3(.978,1.008,1.072);
 return mix(fog,src,exp(-strength*falloff*max(0.f,d-9.f)));
}
float3 fres(float cosTheta,float3 f0){
 float a=saturate(1.f-cosTheta);return f0+(1.f-f0)*(a*a*a*a*a);
}
float3 sunSpec(float nv,float nl,float nh,float vh,float rough,float3 F0){
 float a2=sq(rough*rough);
 float denom=sq(nh)*(a2-1.f)+1.f;
 float D=a2/(denom*denom+.000004f);
 float G=.5f/(nl*sqrt(nv*nv*(1.f-a2)+a2)+nv*sqrt(nl*nl*(1.f-a2)+a2)+.00003f);
 return min(float3(14.f),fres(vh,F0)*D*G*nl);
}
inline float3 perturb(float3 n,float3 pos,float2 uv,float3 sample,float amp){
 float3 xa=dfdx(pos),ya=dfdy(pos);
 float2 ux=dfdx(uv),uy=dfdy(uv);
 float3 a=cross(ya,n),b=cross(n,xa);
 float3 R=a*ux.x+b*uy.x,S=a*ux.y+b*uy.y;
 float inv=rsqrt(max(max(dot(R,R),dot(S,S)),1.e-14f));
 float3 add=(R*(sample.x*2.f-1.f)+S*(1.f-sample.y*2.f))*inv;
 float signD=sign(dot(cross(xa,ya),n));
 return safe(n+amp*add*signD);
}
inline float3 facade(float3 r,float3 p,float rough,texture2d<half> sky,texture2d_array<half> tex,constant Uniform&c){
 float3 rc=skycol(r,sky,c,4.f+rough*3.f);
 float2 q=float2(atan2(r.y,r.x)*2.1f,r.z*2.35f)+p.xy*.009f;
 float4 st=float4(tex.sample(rpt,q,0,level(3.35)));
 float h=(r.z+(p.z-12.f)/54.f)*2.2f-.035f*st.y;
 float tree=smoothstep(.57f,.36f,h+st.x*.63f+st.z*.29f);
 float bld=smoothstep(.38f,.34f,h+hash2(floor(q.xx*5.2f)));
 float3 back=mix(float3(.198,.211,.202),float3(.065,.092,.049),tree);
 back*=.39f+.94f*st.y+.5f*st.z;
 return mix(rc,back,max(tree,.83f*bld));
}
#define TOOLS texture2d_array<half> tex,texture2d_array<half> norms,texture2d<half> sky,depth2d<float> s0,depth2d<float> s1,depth2d<float> s2,texture3d<half> occ,texturecube<half> probe,constant Uniform&c,constant Surf* table
#define FARGS Vary i[[stage_in]],constant Uniform&c[[buffer(0)]],constant Surf* table[[buffer(1)]],texture2d_array<half> tex[[texture(0)]],texture2d_array<half> norms[[texture(1)]],texture2d<half> sky[[texture(2)]],depth2d<float> s0[[texture(3)]],depth2d<float> s1[[texture(4)]],depth2d<float> s2[[texture(5)]],texture3d<half> occ[[texture(6)]],texturecube<half> probe[[texture(8)]]
#define INPUTS tex,norms,sky,s0,s1,s2,occ,probe,c,table
inline Out illuminate(Vary i,bool cut,bool fast,TOOLS){
 float3 v=c.view.p.xyz-i.wp;float dist=length(v);
 v*=1.f/max(.0001f,dist);
 float3 n=safe(float3(i.n));
 if(fast&&i.wp.z<c.anim.x-.08f)discard_fragment();
 uint m=i.m;
 Surf pars=table[m];
 uint idx=uint(pars.a.x);
 float2 uv=i.uv*pars.a.y;
 float rough=pars.a.z,metal=pars.b.x;
 float3 albedo=float3(i.col.rgb);
 float3 un=n;
 float ao=float(i.col.a);
 float3 wp=i.wp,L=c.sun.xyz;
 if(m==97u){
  float2 dotUV=i.uv/.049f;
  float cell=length(fract(dotUV)-.5f);
  float footprint=min(.49f,.49f*length(fwidth(dotUV)));
  float print=saturate(1.-smoothstep(.091f-footprint,.096f+footprint,cell))*(1.f-smoothstep(.19f,.48f,footprint));
  float coverage=.237f+.641f*print;
  if(fast||(c.sample.w>1.f&&fract((.5f+c.sample.z*7.f)/c.sample.w)>coverage))discard_fragment();
  albedo=mix(albedo,float3(.91f,.923f,.926f),print);
  rough=.177f;
  metal=.41f;
 }
 bool grass=m==10||m==11||m==66||m==67;
 bool surface=grass||(m>=12&&m<=19)||m==73||m==86;
 bool leaves=(m>=40&&m<=49)||(m>=60&&m<=63)||m==84||m==85||m==88;
 bool glass=(m>=30&&m<=32)||m==76||m==87;
 bool rail=m==29||m==35||m==36;
 float4 pick=float4(0);
 if(cut){
  pick=leaves ? float4(tex.sample(aniso,uv,idx,bias(.048f))) : float4(tex.sample(rpt,uv,idx,bias(-.22f)));
  float threshold=alphaRef(m,dist);
  if(leaves && c.sample.w>=4.f && !fast){
   // Stratified alpha-to-coverage. A fixed permutation with odd stride for 4/8/16 samples.
   // No dependence on frame number, instance order, screen pixels or floating shifts.
   float stride=c.sample.w>15.f?9.f:(c.sample.w>7.f?5.f:3.f);
   float phase=fract((stride*c.sample.z+.5f)/c.sample.w);
   threshold+=threshold*(phase-.5f)*1.142f;
  }
  if(pick.a<threshold)discard_fragment();
  float3 source=pick.rgb/max(.001f,pick.a);
  if(leaves){
   albedo*=clamp(source*1.63f,.12f,1.66f);
   float lum=dot(source,float3(.299,.587,.114));
   ao*=mix(.78f,1.f,saturate(lum*1.6f));
  }else albedo*=source;
 }else if(idx>0&&idx<38){
  float4 rgb=float4(tex.sample(aniso,uv,idx,bias(-.13f)));
  float3 raw=rgb.rgb*1.66667f;
  float mixv=pars.b.y;
  if(surface){
   float2 xz=wp.xy;
   float3 noise=float3(tex.sample(rpt,xz*.0063f,0).rgb);
   float mult=dot(noise-.5f,grass?float3(.49f,.41f,.21f):float3(.116f,.083f,.062f));
   if(grass){
    float2 other=uv*.473f;
    float3 f=float3(tex.sample(rpt,float2(-other.y,other.x)+noise.xy*.063f,m==10?28:idx).rgb);
    raw=mix(raw,1.67f*f,saturate(.17f+noise.r*.42f));
    albedo*=mix(float3(.856f,.895f,.807f),float3(1.12f,.886f,.813f),saturate(noise.y*2.2f-.64f));
   }
   // Mown central pitch has a finer, more even pile than the park lawns.
   if(m==66u&&wp.x>530.f&&wp.x<618.f&&wp.y>154.f&&wp.y<288.f){
    mult*=.286f;
    raw=mix(float3(1),raw,.78f);
    albedo=mix(albedo,float3(i.col.rgb),.435f);
   }
   albedo*=1.f+mult;
  }
  albedo*=mix(float3(1),clamp(raw,.24f,1.82f),mixv);
  if(!fast){
   float4 f=float4(norms.sample(aniso,uv,idx));
   rough=clamp(rough*(1.f+(f.w-.6f)*.5f),.135f,.98f);
   n=perturb(n,wp,uv,f.xyz,pars.a.w*(1.f-smoothstep(74.f,220.f,dist)));
  }
 }
 // Smooth sheen of raised gold leaf on the raked granite at South Gate.
 if(m==27u&&abs(wp.x)<7.6f&&abs(wp.y)<1.14f&&wp.z<2.3f){
  rough=.342f;metal=.611f;
 }
 // Brushed, sun-warmed metal on the pale stone of East Nine. Keep the
 // raised signs readable against masonry in the springier morning light.
 if(m==27u&&wp.x>1208&&wp.x<1334&&wp.y>637&&wp.y<815&&wp.z>8.8f){
  albedo=mix(albedo,float3(1.f,.798f,.457f),.757f);metal=.52f;rough=.398f;
 }
 // Glazed clay roofs in the two parts of Jinghu are worn, rather than mirror-polished.
 if((m==8u||m==34u)&&wp.x>214&&wp.x<382&&wp.y>281&&wp.y<337&&wp.z>3&&wp.z<10)
  rough=max(.468f,rough);
 if(m==96u){
  // Smooth stone, world-space grain with no rectangular paving joints.
  float3 w=wp-float3(.148,122.327,11.);
  float2 ax=float2(w.x+.71f*w.y+.148f*w.z,w.z+w.y*.294f-w.x*.277f);
  float3 a=float3(tex.sample(aniso,ax*.58f,0).rgb);
  float3 b=float3(tex.sample(aniso,ax*3.37f,0).rgb);
  float d=dot(a-.49f,float3(.09,.046,.008))+.074*(b.b-.5f);
  albedo*=float3(1.f+d,1.f+d,1.f+.864*d);
  rough=.58f+clamp(d,-.045f,.045f);
 }
 if(m==91u||m==92u){
  float4 details=float4(tex.sample(aniso,uv,0));
  if(m==91u)rough=max(.535f,rough);
  float grit=dot(details.rgb-.5f,float3(.134,.246,.55));
  albedo*=1.f+grit;
  if(m==92u){
   float2 tile=i.uv*float2(1.11f,1.667f),w=max(fwidth(tile),.001f);
   float2 dist=abs(fract(tile+.5f)-.5f);
   float2 gr=(1.f-smoothstep(.001f,.006f+.48f*w,dist))*min(.018f/w,1.f);
   float joint=max(gr.x,gr.y);
   albedo*=1.f-.234f*joint+.065f*(hash2(floor(tile))-.5f);
   rough+=.18f*joint;
  }
 }
 if(m==94u||m==95u){
  float2 tile=i.uv*(m==94?float2(9.0,20.0):float2(3.3,8.3)),w=max(fwidth(tile),.001f);
  float2 edge=abs(fract(tile+.5f)-.5f);
  float2 line=(1.f-smoothstep(.015f,.052f+.43f*w,edge))*min(.154f/w,1.f);
  float joint=max(line.x,line.y);
  float tone=(hash2(floor(tile))-.5f)*(1.f-saturate(length(w)));
  albedo*=1.f-.228f*joint+.093f*tone;
  rough+=.25f*joint;
 }
 if(m==76u){
  float2 q=i.uv;
  float2 cell=fract(q);
  float aa=clamp(max(fwidth(q.x),fwidth(q.y))*.44f,.003f,.18f);
  float style=floor((q.y+.00001f)*.01f);
  float2 width=style==2?float2(.37f,.30f):style==7?float2(.47,.44):style==1?float2(.374,.31):style==6?float2(.35,.34):float2(.296,.272);
  float2 local=abs(cell-float2(.50,.468));
  float border=max(local.x-width.x,local.y-width.y);
  float frame=smoothstep(.031f+aa,.026f-aa,border);
  float pane=smoothstep(.0f+aa,-.008f-aa,border);
  float barSize=min(abs(fract(cell.x*3.f+.0f)-.5f)*.333f,abs(cell.y-.303f));
  float bevel=smoothstep(.013f+aa,.004f-aa,barSize);
  float variation=hash2(floor(q)+floor(wp.xx*.00001f));
  float3 jamb=style==7?float3(.22,.27,.3):mix(float3(.48,.52,.52),float3(.81,.8,.75),variation);
  albedo*=1.f-.16f*(1.f-smoothstep(.02f,.16f,cell.y));
  albedo=mix(albedo,jamb,frame);
  albedo=mix(albedo,float3(.175,.255,.295)*(.42f+variation*.91f),pane*(1.f-.82f*bevel));
  float shutterLine=step(variation,.25f)*smoothstep(.06f,.0f,abs(cell.x-.58f)-.133f)*pane;
  albedo=mix(albedo,float3(.54,.56,.52),shutterLine*.723f);
  ao*=mix(1.f,.67f+.21f*cell.y,frame);
  metal=.42f*pane;
  glass=pane>.48f;
  rough=mix(.82f,.24f,pane);
 }
 if(!fast){
  if((m>=1&&m<=9)||m==24||m==74||m==91||m==94||m==95||m==76&&!glass){
   float side=1.f-abs(un.z);
   float2 xz=float2(wp.x+wp.y*.919f,wp.z);
   float3 coarse=float3(tex.sample(rpt,xz*float2(.21f,.057f),0).rgb);
   float grime=saturate(dot(coarse-.46f,float3(1.2f,.72f,.41f)));
   float damp=1.f-smoothstep(.21f,2.44f+coarse.g,wp.z);
   float width=1.f-smoothstep(80.f,250.f,dist);
   float3 stain=1.f-width*side*(grime*grime*.079f+damp*(.037f+.146f*grime))*float3(1.12f,1.08f,1.f);
   float3 mottled=float3(tex.sample(rpt,wp.xy*.057f+wp.z*.028f,0).rgb);
   albedo*=stain*(1.f+.076f*(mottled.g-.5f));
   rough=clamp(rough+grime*.063f,.14f,1.f);
  }else if(m==29u&&dist<16.f){
   float2 scuff=float2(uv.x*10.1f,uv.y*.263f);
   float3 t=float3(tex.sample(aniso,scuff,26).rgb);
   float w=abs(dot(un,c.car.u.xyz));
   float polish=smoothstep(.905f,.995f,w);
   albedo*=.966f+.087f*(t.g-.45f)+.048f*polish;
   rough+=.057f-.041f*polish+.061f*(t.b-.45f);
  }else if(m==35u||m==36u){
   float3 cover=float3(tex.sample(aniso,uv*4.f,37).rgb);
   albedo*=.972f+.12f*(cover.r-.39f);
   rough+=.032f*cover.b;
  }
 }
 // Distant former car park at the Yujia junction. Subdue the local
 // aggregate period, keep expansion joints and the worn parking lines.
 if(m==24u&&wp.x>1406.f&&wp.x<1582.f&&wp.y>864.f&&wp.y<970.f&&abs(wp.z-.0735f)<.018f){
  float w=float(tex.sample(rpt,wp.xy*.019f,0).g);
  albedo=mix(albedo,float3(i.col.rgb)*(.984f+.083f*(w-.43f)),.836f);
  n=safe(mix(n,un,.881f));
 }
 // Reduce repeating coarse aggregate in the viaduct and preserve the fine concrete seams.
 if((m==24u||m==1u||m==74u)&&wp.x>1096.f&&wp.x<1189.f&&wp.y>831.f&&wp.y<915.f){
  float amount=smoothstep(1096.f,1115.f,wp.x)*(1.f-smoothstep(1172.f,1189.f,wp.x));
  float3 raw=float3(i.col.rgb);
  albedo=mix(albedo,raw*(.939f+.058f*saturate(wp.z*.12f+.44f)),.848f*amount);
  n=safe(mix(n,un,amount*.876f));
 }
 if(!leaves&&dot(n,v)<-.06f)n=-n;
 if(dot(un,v)<0&&!leaves)un=-un;
 float3 base=pow(clamp(albedo,.01f,1.1f),float3(2.2f));
 float nl=dot(n,L),nv=max(.035f,dot(n,v));
 float skyA=ambientSky(wp+un*(glass?2.36f:1.35f),occ,c);
 if(rail)skyA=max(skyA,.48f);
 float shade=1.f;
 if(nl>-.03f||leaves||glass||m==54){
  shade=shadowTerm(wp,un,dot(un,L),s0,s1,s2,c);
 }
 float3 H=safe(v+L);
 float3 sunlight=float3(1.923f,1.581f,1.174f);
 float up=saturate(n.z*.5f+.5f);
 float3 dome=mix(float3(.156f,.139f,.116f),float3(.264f,.345f,.482f),up);
 dome*=.81f+.19f*dot(n,float3(-.69,-.38,.615f));
 float3 ambience=dome*((.186f+.814f*skyA)*(.99f+.01f*shade)*c.options.y);
 ambience+=float3(.071,.052,.035)*(1.f-up)*skyA;
 float3 outc;
 if(leaves){
  float lam=saturate(dot(n,L)*.66f+.48f);
  float tr=pow(saturate(dot(-v,L)),3.6f);
  float transluc=(.22f+.78f*tr)*(.65f+.35f*saturate(-nl));
  float3 back=float3(1.45,1.085,.347)*transluc;
  float3 radiance=(ambience*1.129f+.047f*float3(.88,.97,.445))*ao;
  radiance+=shade*sunlight*(float3(.86f*lam)+back)*(.61f+.39f*ao);
  outc=base*radiance*ao;
  outc+=shade*(.02f*lam+.06f*tr)*pow(saturate(dot(n,H)),5.f)*float3(1,.79,.53);
 }else{
  float3 F0=mix(float3(.0315f),base,metal);
  float3 reflectRay=reflect(-v,n);
  float nlpos=saturate(nl);
  float3 reflected=0.f;
  if(glass&&i.extra>5.5h&&i.extra<6.4h){
   F0=float3(.082f,.10f,.13f);
   reflected=facade(reflectRay,wp,.19f,sky,tex,c)*.67f;
   rough=.157f;
  }else if(glass){
   float h=hash2(floor(wp.xz/float2(2.8f,3.8f))+floor(wp.y/2.6f));
   base*=.43f+1.23f*h;
   F0=float3(.116f,.151f,.202f);
   float curtains=smoothstep(.77f,.885f,h+.094f*sin(i.uv.x*33.f));
   base+=float3(.086,.069,.056)*curtains;
   reflected=facade(reflectRay,wp,rough,sky,tex,c)*(metal+.64f);
   ambience+=float3(.077,.101,.136);
   // Darker, less reflective strip windows on the computing terraces.
   if(wp.x>1447&&wp.x<1681&&wp.y>335&&wp.y<509&&wp.z>.39f&&m==30u){
     reflected*=.665f; base*=.967f; F0*=.964f; base+=float3(.014f,.026f,.021f);
   }
  }else if(metal>.18f||rough<.47f){
   float3 env=skycol(reflectRay,sky,c,3.5f+rough*5.6f);
   float tree=saturate((.27f-reflectRay.z)*3.2f)*saturate(1.f-wp.z*.033f);
   float3 ground=mix(float3(.229,.221,.19),float3(.064,.077,.051),tree);
   reflected=mix(ground,env,smoothstep(-.05f,.265f,reflectRay.z));
   if(m==29||m==35||m==28){
    float2 q=(wp.xy+reflectRay.xy*9.f)*.038f;
    float3 cover=float3(tex.sample(rpt,q,0,level(2.9)).rgb);
    float shelter=saturate((1.f-skyA)*(.82f+1.86f*cover.y))*saturate((.79f-reflectRay.z+cover.x)*1.5f);
    reflected=mix(reflected,ground*(.34f+cover.y),shelter);
   }
   reflected*=.36f+.64f*skyA;
  }
  if(!fast&&c.options.x>2.5f&&dist<62.f&&(glass||rail||metal>.18f||rough<.385f)){
   // Incident light field measured from a point moving with the car, with a
   // smoothed radial depth in alpha for the short parallax correction.
   float3 from=wp-(c.eye.p.xyz+2.65f*c.eye.f.xyz);
   float mip=clamp(rough*rough*9.f+rough*3.1f+.38f,1.27f,6.6f);
   float3 ray=reflectRay;
   float3 trial=safe(ray+from*(.68f/(16.f+.4f*dist)));
   float depthLocal=clamp(float(probe.sample(lin,trial,level(2.81f)).a),4.8f,81.f);
   ray=safe(ray+from*(.82f/(max(depthLocal,.57f*dist)-min(dot(ray,from)*.46f,depthLocal*.58f))));
   float3 irradiance=clamp(float3(probe.sample(lin,ray,level(mip)).rgb),.002f,3.8f);
   float local=(1.f-smoothstep(rail?11.f:21.f,rail?36.f:61.f,dist));
   float mixLocal=local*(glass?.63f:(rail?.756f:.565f));
   reflected=mix(reflected,irradiance*(glass?1.13f:1.034f),mixLocal);
  }
  float3 light=ambience*ao+sunlight*nlpos*shade;
  float3 diff=base*light*(1.f-metal);
  outc=diff*ao;
  if(rough<.84f){
   float3 direct=sunSpec(nv,nlpos,saturate(dot(n,H)),saturate(dot(v,H)),rough,F0);
   outc+=direct*shade*sunlight*ao;
   if(wp.x>1127.f&&wp.x<1137.f&&wp.y>855.f&&wp.y<886.f&&wp.z>-.98f&&wp.z<1.35f&&m==33)outc+=base*.312f;
   outc+=reflected*fres(nv,F0)*(.97f-.52f*rough)*ao*ao;
  }
  if(m==27u&&wp.x>1208&&wp.x<1334&&wp.y>637&&wp.y<815&&wp.z>8.8f)
   outc+=base*.224f*ao;
  if(wp.x>1447&&wp.x<1681&&wp.y>335&&wp.y<509&&wp.z>.53f&&(m==7u||m==1u))
   outc+=base*(.267f-.098f*nlpos)*ao;
  if(m==54)outc+=base*(.79f*(1.f-nlpos)*shade+.32f);
  if(m>=50&&m<=53||m==83)outc+=base*.058f;
  if(pars.b.z>0.f)outc+=base*pars.b.z;
  if(m==80)outc+=base*1.9f;
  if(m==89)outc+=base*float3(.161,.105,.08);
  // The north-facing museum receives warm bounce from the paved court and leaves.
  if(abs(wp.x+27.73f)<15.36f && wp.y>391.37f && wp.y<395.463f && wp.z>1.03f){
   float returnL=saturate(dot(n,float3(.01f,.928f,.171f))+.149f);
   float bounce=(m==50u?.296f:m==33u?.223f:m==4u?.128f:.054f);
   outc+=base*float3(1,.845f,.69f)*returnL*bounce*ao;
  }
  if(wp.x>441.f&&wp.x<672.f&&wp.y>761.f&&wp.y<902.f&&!leaves&&m!=29u&&m!=35u){
   float w0=smoothstep(761.f,793.f,wp.y)*(1.f-smoothstep(891.f,902.f,wp.y))*smoothstep(441.f,466.f,wp.x)*(1.f-smoothstep(651.f,672.f,wp.x));
   outc+=base*float3(.059,.055,.044)*saturate(1.f-shade*nlpos)*ao*w0;
  }
  if(m==96)outc+=base*float3(.071,.068,.05)*ao;
 }
 outc=atmosphere(outc,-v,dist,wp.z,c);
 Out o;
 o.rgb=half4(half3(max(outc,0.f)),fast?half(min(dist,590.f)):1.h);
 o.ns=half4(half3(n),(i.extra>4.5h&&i.extra<5.5h)?-1.h:(leaves?.24h:(m==29?.76h:1.h)));return o;
}
fragment Out mainFS(FARGS){return illuminate(i,false,false,INPUTS);}
fragment Out alphaFS(FARGS){return illuminate(i,true,false,INPUTS);}
fragment half4 refFS(FARGS){return illuminate(i,false,true,INPUTS).rgb;}
fragment half4 refAlpha(FARGS){return illuminate(i,true,true,INPUTS).rgb;}
constant float4 birdPonds[]={float4(245.6400,326.0000,0.0360,0.2120),float4(240.7100,329.2700,-0.2400,0.3070),float4(240.3900,326.3500,-0.0810,0.2630),float4(236.7600,323.6200,-0.0970,0.2790),float4(233.3800,330.5200,-0.1300,0.3500)};
float2 ripples(float2 p, float time){
 float2 d=float2(0);
 for(int j=0;j<5;j++){
  float t=float(j)*2.375f;float2 v=float2(cos(t),sin(t));
  float k=3.f+j*3.47f;
  d+=(.011f-.001f*j)*v*cos(dot(v,p)*k+time*sqrt(9.8f*k)*.62f);
 }
 return d;
}
fragment Out waterFS(FARGS,texture2d<half> reflection[[texture(7)]],texture2d<half> stream[[texture(14)]]){
 float3 v=c.view.p.xyz-i.wp;
 float d=length(v);v=normalize(v);
 float2 p=i.wp.xy;
 float t=c.settings.x;
 float4 w1=float4(tex.sample(rpt,p*.009f+float2(-t*.004f,t*.003f),0));
 float4 w2=float4(tex.sample(rpt,p*.019f+float2(t*.007f,t*.008f),0));
 float2 delta=(w1.yz+w2.yz-1.f)*float2(.037,.031);
 delta+=ripples(p,t)*(1.f-smoothstep(12.f,108.f,d));
 // Local wakes, referred to the same bent wave fronts as the moving bodies.
 if(p.x>222&&p.x<252&&p.y>309&&p.y<334){
  float tidal=clamp(t-66.8f,-6.f,6.f);
  for(int j=0;j<5;j++){
   float4 a=birdPonds[j];
   float2 e=p-a.xy-tidal*a.zw;
   float2 f=normalize(a.zw);
   float dst=length(e);
   float k=dst+.73f*dot(e,f);
   float ring=sin(k*18.f-5.f*t)*.057f*smoothstep(.1f,.29f,dst)*exp(-k*.83f);
   delta+=(e/max(.01f,dst)+f*.73f)*ring;
  }
 }
 float3 n=normalize(float3(delta,1));
 float nv=saturate(dot(n,v));
 float2 refl=i.clip.xy*c.resolution.zw;
 float2 off=float2(dot(float3(delta,0),c.eye.r.xyz),-dot(float3(delta,0),c.eye.u.xyz));
 float k=.51f-(.27f*nv);
 refl=clamp(refl+off*k,.002f,.998f);
 float3 r=float3(reflection.sample(lin,refl,level(clamp(.22f+log2(1.f+d*.016f)*.57f,.14f,3.3f))).rgb);
 if(i.wp.z< -2.f)r=float3(stream.sample(lin,refl,level(clamp(.22f+log2(1.f+d*.016f)*.57f,.14f,3.3f))).rgb);
 float fresnel=.165f+.835f*pow(saturate(1.f-nv),3.7f);
 float shade=shadowTerm(i.wp,n,dot(n,c.sun.xyz),s0,s1,s2,c);
 float3 under=pow(float3(i.col.rgb),float3(2.2f))*(.36f+.64f*shade)*(.61f+.51f*w1.x);
 float s=pow(max(0.f,dot(reflect(-v,n),c.sun.xyz)),2100.f);
 float3 outc=mix(under,r*float3(.88,.961,.99),fresnel)+float3(1,.84,.59)*s*shade*6.f;
 outc=atmosphere(outc,-v,d*.72f,i.wp.z,c);
 return {half4(half3(outc),1.h),half4(half3(n),.44h)};
}
float viewZ(float a){return .065f/max(a,.0000001f);}
kernel void aoPass(constant Uniform&c[[buffer(0)]],depth2d<float> depth[[texture(0)]],texture2d<half,access::read> ns[[texture(1)]],texture2d<half,access::write> ao[[texture(2)]],uint2 id[[thread_position_in_grid]]){
 uint2 pixel=id*2+1;
 float2 uv=(float2(pixel)+.5f)*c.resolution.zw;
 float z=viewZ(depth.sample(pt,uv));
 float4 surf=float4(ns.read(pixel));
 if(z>450.f||surf.w<=0.f){ao.write(half4(1),id);return;}
 float3 n=surf.xyz;
 float3 center=z*unproject(uv,c.eye);
 int count=c.options.x>1.5f?22:14;
 float turn=hash2(float2(id%4u)+c.sample.z*.549f);
 float angle=turn*T;
 float2 dir=float2(cos(angle),sin(angle));
 float radiusV=clamp(.65f+z*.079f,1.f,7.3f);
 float pixR=clamp(radiusV/(2.f*z*c.view.r.w)*c.resolution.x,7.f,143.f);
 float occ=0.f;
 for(int k=0;k<count;k++){
  dir=float2(-.73737f*dir.x-.67549f*dir.y,.67549f*dir.x-.73737f*dir.y);
  float q=(k+.5f)/count;
  float2 offs=round(dir*(2.f+q*q*pixR));
  float2 tc=uv+offs*c.resolution.zw;
  float zz=viewZ(depth.sample(pt,tc));
  float3 delta=unproject(tc,c.eye)*zz-center;
  float l2=dot(delta,delta)+.0001f;
  float facing=saturate((dot(n,delta)-.0047f)*rsqrt(l2)-.082f);
  float w=saturate(1.f-l2/(radiusV*radiusV));
  occ+=facing*w;
 }
 float val=clamp(1.f-occ*(3.25f/count)*surf.w,.30f,1.f);
 ao.write(half4(half(val)),id);
}
inline float3 blurred(float3 input,float2 uv,float z,float speed,float2 velocity,texture2d<half> color,depth2d<float> depth,constant Uniform& c){
 float pixels=min(178.f,speed);
 int samples=min(c.options.x>1.f?29:19,int(pixels*.54f)+3);
 if(speed<.95f||c.options.w<.5f)return input;
 velocity*=pixels/speed;
 float3 sum=input;float den=1.f;
 float off=hash2(uv*c.resolution.xy+c.sample.z*.378f);
 for(int j=0;j<samples;j++){
  float t=(float(j)+off)/float(samples)-.5f;
  float2 p=uv+t*velocity;
  float dz=viewZ(depth.sample(pt,p));
  float w=saturate((dz/z-.51f)*4.5f)*saturate((3.3f-dz/z)*1.5f);
  w*=1.0f-.36f*abs(t);
  float3 s=float3(color.sample(lin,p,level(0)).rgb);
  sum+=s*w;den+=w;
 }
 return sum/den;
}
kernel void resolve(constant Uniform&c[[buffer(0)]],texture2d<half> color[[texture(0)]],texture2d<half> ao[[texture(1)]],depth2d<float> depth[[texture(2)]],texture2d<half,access::read_write> accum[[texture(3)]],texture2d<half,access::read> ns[[texture(4)]],uint2 id[[thread_position_in_grid]]){
 float2 uv=(float2(id)+.5f)*c.resolution.zw;
 float z=viewZ(depth.sample(pt,uv));
 float3 dir=unproject(uv,c.eye);
 float3 wp=c.eye.p.xyz+min(4000.f,z)*dir;
 float2 velocity=uvScreen(wp,c.next)-uvScreen(wp,c.prev);
 float speed=length(velocity*c.resolution.xy);
 float3 col=float3(color.sample(pt,uv,level(0)).rgb);
 float aoVal=1;
 if(z<430.f){
  float2 a=c.resolution.zw*1.25f;
  aoVal=float(ao.sample(lin,uv).r)*.36f;
  aoVal+=.16f*float(ao.sample(lin,uv+a).r+ao.sample(lin,uv-a).r+ao.sample(lin,uv+float2(-a.x,a.y)).r+ao.sample(lin,uv+float2(a.x,-a.y)).r);
  aoVal=mix(aoVal,1.f,saturate(speed/35.f)*.6f);
 }
 if(ns.read(id).w<-.5h)speed=0.f;
 float3 radiance=blurred(col,uv,z,speed,velocity,color,depth,c)*aoVal;
 if(c.sample.z>0.f){
  float3 prior=float3(accum.read(id).rgb);
  radiance=mix(prior,radiance,1.f/(c.sample.z+1));
 }
 accum.write(half4(half3(radiance),1.h),id);
}
kernel void makeGlow(constant Uniform&c[[buffer(0)]],texture2d<half> image[[texture(0)]],texture2d<half,access::write> target[[texture(1)]],uint2 id[[thread_position_in_grid]]){
 float3 signal=0;
 for(int k=0;k<4;k++){
  float2 f=float2(k%2,k/2)*2.f+1.f;
  float3 rg=float3(image.sample(lin,(float2(id)*4.f+f)*c.resolution.zw,level(0)).rgb);
  float peak=max(rg.r,max(rg.g,rg.b));
  signal+=rg*smoothstep(.35f,1.63f,peak)*.25f;
 }
 target.write(half4(half3(signal),1.h),id);
}
float3 filmic(float3 x){
 // daylight filmic shoulder, hue preserving highlights
 float y=dot(x,float3(.24,.68,.08));
 float3 t=x*(2.15f*x+.055f)/(x*(2.06f*x+.758f)+.155f);
 float l=y*(2.15f*y+.055f)/(y*(2.06f*y+.758f)+.155f);
 t=mix(t,x*(l/(y+.00001f)),.1f);
 float g=dot(t,float3(.24,.68,.08));
 t=mix(float3(g),t,.947f);
 return saturate(t);
}
kernel void pack(constant Uniform& c[[buffer(0)]],device uchar4*dst[[buffer(1)]],texture2d<half> image[[texture(0)]],texture2d<half> glow[[texture(1)]],depth2d<float> depth[[texture(2)]],uint2 id[[thread_position_in_grid]]){
 float2 uv=(float2(id)+.5f)*c.resolution.zw;
 float2 unit=uv-.5f;
 float3 col=float3(image.sample(lin,uv,level(0)).rgb);
 float3 bloom=0;
 for(int j=0;j<=5;j++){
  bloom+=float3(glow.sample(lin,uv,level(float(j))).rgb)*(.013f+.0013f*j);
 }
 float3 dv=normalize(unproject(uv,c.eye));
 float cost=saturate(dot(c.sun.xyz,dv));
 float3 a=screenXY(c.eye.p.xyz+c.sun.xyz*10.f,c.eye);
 if(a.z>2.f&&cost>.35f){
  float2 su=a.xy/a.z*float2(.5f,-.5f)+.5f;
  float fade=smoothstep(.72f,.41f,max(abs(su.x-.5f),abs(su.y-.5f)));
  float visibility=0.f;
  for(int j=0;j<8;j++){
   float b=j*.785398f;
   visibility+=step(depth.sample(pt,su+float2(cos(b)*.003,sin(b)*.005)),.000023f)*.125f;
  }
  bloom+=visibility*fade*float3(1,.667,.323)*(.132f*pow(cost,6.f)+.248f*pow(cost,51.f)+.62f*pow(cost,490.f));
 }
 float3 radiance=(col+bloom*c.anim.z)*c.anim.w;
 float vig=sq(dot(unit,unit));radiance*=1.f-.418f*vig;
 radiance*=float3(1.012f,1.001f,.992f);
 float3 result=filmic(max(radiance*.91f,.0002f));
 result=pow(result,float3(.45454545f));
 // Shoulder for sunlit enamel and a low toe that leaves detail in foliage.
 float density=dot(result,float3(.244,.661,.095));
 float3 neutral=float3(density);
 float high=smoothstep(.531f,.922f,density);
 float toe=1.f-smoothstep(.098f,.53f,density);
 float satGain=1.032f+.039f*toe-.106f*high;
 result=mix(neutral,result,satGain);
 float3 cast=mix(float3(.003,.004,.006),float3(.016,.006,.003),high);
 result=result*(1.f-cast)+cast;
 result-=float3(.019,.016,.014)*(1.f-high*.748f)*smoothstep(.017f,.121f,density);
 result=pow(max(result,.003f),float3(1.015f,1.011f,1.014f));

 float deep=1.-smoothstep(.035f,.339f,density);
 result+=float3(.005f,.012f,.0165f)*deep;
 float gold=smoothstep(.08f,.32f,result.g-result.b)*smoothstep(-.13f,.145f,result.r-result.g);
 result+=gold*float3(.016f,.013f,.0f)*(1.-high*.59f);
 float rnd=hash2(float2(id)+.931f);
 result+=.00392f*(rnd-.5f);
 dst[id.x+id.y*uint(c.resolution.x)]=uchar4(uchar3(saturate(result.bgr)*255.f+.5f),255);
}
