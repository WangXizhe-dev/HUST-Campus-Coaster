// Macro LOD of the black swans. Same transforms, clock, motion, and dimensions as the ride.
#include "detail.hpp"
u32 dark=M(CLOTH,0x211e21),warm=M(CLOTH,0x302d30),jet=M(PAINT,0x08070b),wine=M(PAINT,0x652519);
void swan(Mesh &m){
 // Waterline and down
 auto body=[](float f,float a,float g=0.f){
   float t=-1+2*sat(f),s=sqrtf(max(.000001f,1-t*t));
   float w=.238f*(1+.055f*t+.096*cos(3*t));
   return V((s*w+g)*sin(a),-.061+.503*t,.091-.04*t+(s*.198+g)*cos(a));
 };
 patch(m,51,55,[&](float x,float t){return body(t,tau*x);},[&](float x,float y){return shade(dark,1.08+.22*sin(x*tau*27+sin(y*45))+.17*cos(y*59));});
 // Rounded overlapping back feathers. Each feather is a single compound curved surface.
 for(int i=0;i<15;i++){
   float t=.153f+.055f*i;
   int count=22;
   for(int j=0;j<count;j++){
    float a=-2.05f+4.1f*(j+.5f*(i%2)+rr(-.132,.132))/count,ph=rr(-2.2,2.2);
    float h=rr(.012,.024),w=rr(.114,.162),len=rr(.106,.152),y=t+rr(-.014,.014);
    float raise=smooth((.58f-y)*3.3f)*smooth(1.7f-abs(a));
    float light=rr(.68,1.12);
    auto tip=[&](float x,float z){
     float u=sinf(PI*(x-.5f));
     float v=z-z*z*.211f*(1.f-sqrtf(max(0.f,1.f-u*u)));
     float b=a+w*(u*(.31+.69*sin(2.342*v))+sin(v*3+ph)*.14f)+.048*sin(PI*v);
     float c=y-len*v;
     return body(c,b,.013f+(.068f-v*.034f)*raise+h*v*(1-u*u*.52f)+.013f*raise*v)
        +Z*(.068f*v*v*raise+.0007f*sin(v*92+u*5))+X*((a<0?-1:1)*raise*.033f*v*v);
    };
    patch(m,9,13,tip,[&](float x,float v){
     float rim=smooth((v-.755f)*4.084f);
     return shade(warm,(.67f+.388f*v+.56f*rim+.27f*raise+.064f*cos(PI*x*7))*light);
    });
   }
 }
 // Upturned primaries
 for(float s:{-1.f,1.f})for(int j=0;j<13;j++){
  float x=j/12.f,lift=rr(.011,.069),curl=rr(.019,.059);
  V a(s*(.012+.196*x),-.084+.025*x,.31-.119*x);
  V tip(s*(.022+.197*x),rr(-.516,-.39)+.076*x,.328+lift-.189*x);
  u32 tint=shade(warm,rr(.728,1.266));
  patch(m,12,17,[&](float u,float v){
   float w=sin((u-.5)*PI);
   float q=v-.138*v*v*(1-sqrtf(max(0.f,1.f-w*w)));
   float width=(.036+.021*sin(q*PI))*(1-.46f*q*q*q);
   V side=V(s,0,-.64f*x);
   return mixv(a,tip,q)+side*(width*w)+Z*(.027*(1-w*w)-.056*sin(q*PI)+q*q*q*.031)-Y*curl*sin(q*PI)+X*s*q*q*curl*sin(4.6*x+2*q);
  },[&](float u,float v){return shade(tint,(.723f+.587f*v+.411*smooth((v-.876)*6.7))*(1+.17f*cos(u*6.28)));});
 }
 size_t neckID=m.v.size();
 // Smooth tapered neck. The S profile and head follow the source bird's skeleton.
 Sweep neck{{
  {{0,.226,.03},.132,.132},{{0,.302,.138},.123,.133},{{0,.323,.224},.077,.093},{{0,.314,.345},.052,.064},
  {{.002,.289,.461},.044,.052},{{.008,.268,.581},.041,.045},{{.014,.266,.684},.0425,.043},
  {{.016,.286,.752},.049,.051},{{.012,.342,.795},.056,.058},{{.004,.398,.798},.053,.052},
  {{-.004,.438,.782},.037,.04}}};
 pipeSpline(m,neck,X,dark,48,98,.023f);
 for(int j=0;j<43;j++)for(int k=0;k<19;k++){
    float a=tau*(k+.5*(j%2)+rr(-.16,.16))/19,t=.101f+j*.018f+rr(-.003,.003);
    V u=neck.tangent(t),b=cross(u,X),n=X*cos(a)+b*sin(a);
    auto d=neck.at(t);
    V top=d.p+(d.r*X*cos(a)+d.h*b*sin(a))*.906;
    float l=rr(.015,.021);
    m.oval(top,top+n*.0059-u*l,d.r*.126f,.0033,shade(dark,rr(.842,1.596)),6,4,b*cos(a)-X*sin(a));
 }
 m.orb({.007,.384,.794},{.069,.098,.066},dark,36,23);
 // A low triangular red upper mandible, ivory band, nail, chin line, and paired nares.
 u32 scarlet=M(PAINT,0xec3127),rose=M(PAINT,0xd01812),ivory=M(PAINT,0xffece0);
 auto beak=[](float a,float t){
  float w=.034-.008*t+.002*sin(2*PI*t);
  float h=(.032f-.021f*t+.006f*cos(5.2*t))*(sin(a)>0?1.f:.64f);
  float trim=1-.657*powf(t,22);
  return V(.004f-.009*t+cos(a)*trim*w,.437+.139f*t,.790-.051f*t-.009*t*t+h*sin(a)*trim);
 };
 patch(m,32,63,[&](float u,float v){return beak(tau*u,v);},[&](float u,float v){
    if(v>.738&&v<=.858)return ivory;
    if(v>.946)return shade(rose,1.064);
    return u>.5?rose:scarlet;
 });
 m.orb({-.005,.575,.731},V(.0097,.003,.006),rose,14,9);
 for(float s:{1.f,-1.f}){
   V eye={.006+s*.0577,.418,.809};
   m.orb(eye,V(.007,.013,.012),M(CLOTH,0x1b1416),17,8);
   m.orb(eye+X*(.004*s),V(.0055,.009,.009),wine,17,10);
   m.orb(eye+X*(.007*s),V(.004,.0065,.0067),jet,18,11);
   m.orb(eye+V(.0106*s,.001,.0035),V(.00141),M(LIGHT,0xfff9ff),8,5);
   V a=beak(s>0?.48:PI-.48,.406);
   m.orb(a,V(.0021,.0081,.0026),M(PAINT,0x560b09),13,7,X,unit(Y-Z*.37),unit(Z+Y*.37));
   vector<V> rim;
   for(int j=0;j<=14;j++)rim.push_back(beak(s>0?-.265:PI+.265,.018+.927*j/14));
   m.curve(rim,.00112,M(CLOTH,0x740f0f),6);
 }
 for(size_t j=neckID;j<m.v.size();j++){
   auto &v=m.v[j]; V &p=v.p; V swivel(.01,.275,.7);
   float lift=smooth((p.z-.13f)/.5189f);
   float ang=.536f*smooth((p.z-.51f)/.217f);
   p=swivel+(p-swivel).rot(ang);
   p.z+=lift*.079f;
   p.y+=lift*.018f;
   V normal(float(v.n&255),float((v.n>>8)&255),float((v.n>>16)&255));
   v.n=nmcode(unit(normal/127.5f-V(1)).rot(ang),float(v.n>>24)/255.f);
 }
}
int main(){
 Pack out("plume");Mesh m(0,154,ACTOR);swan(m);
 ifstream file("swans.dat");float x,y,u,v;
 while(file>>x>>y>>u>>v){
  V f=unit(V(u,v)),r=-f.perp();
  m.instance(Transform(V(x,y,-.28),r,f,Z),V(1.083),7,{66.8,len(V(u,v)),6.f,2.366});
 }
 out.add(m);
}
