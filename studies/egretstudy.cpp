// Near-field feather vanes on the ride egret, using the original 16 primary curves per wing.
#include "detail.hpp"
u32 chalk=M(CLOTH,0xf5f3ea),silver=M(CLOTH,0xe6e5de),ochre=M(PAINT,0xe7a229),black=M(CLOTH,0x2d2726);
V point(int s,float d,float u){
 float a=.216f*sinf(PI*d)+.092f-.336f*pow(d,2.96);
 float w=(.293-.091f*d*d)*(1-.66f*powf(d,9));
 float h=.064f*sin(PI*d)-.032f*pow(u-.26f,2);
 return V(s*(.038+d*.67),a-u*w,h);
}
u32 bend(float d){return fxcode(31,sat(d*2.7),d);}
void flightFeathers(Mesh&m,int s){
 for(int s2:{1,-1}){
  patch(m,56,17,[&](float d,float u){
    V t=point(s,d,u);t.z+=s2*(.009+.011*(1-d))*sin(pow(u,.65f)*PI);
    return t;
  },[&](float d,float u){return shade(chalk,1-.084*u);},[&](float d,float){return bend(d);});
 }
 // Shape the stretched primaries, including an opaque centre shaft and two cambered vanes.
 for(int layer=0;layer<=2;layer++){
  int count=layer==0?16:layer==1?23:31;
  for(int j=0;j<count;j++){
   float d=(j+.21f)/count,skew=rr(-.064,.074),tone=rr(.865,.99);
   V root=point(s,d,.21);
   V end=point(s,d,.998)+V(s*(.028+.179*d*d),-.053-.085*d,.019+skew*.224);
   if(layer){
    root=point(s,d,.065);
    end=mixv(root,end,(layer==1?.682:.448)+rr(-.026,.018));
   }
   V axis=unit(end-root),chord=unit(cross(axis,Z))*s;
   float w=layer==0?.039f:(layer==1?.027f:.022f);
   float lift=layer==0?0:layer*.009;
   auto face=[&](float x,float t){
    float u=sin((x-.5f)*PI);
    float v=t-t*t*(.089+.088*d)*(1-sqrtf(max(0.f,1.f-u*u)));
    float wid=w*(.69+.41*sin(PI*v)-.185*d-.131*pow(v,4));
    V p=mixv(root,end,v)+chord*(u*wid+.014*sin(PI*v));
    p.z+=.011f*sin(PI*v)+.008*(1-u*u)+lift*(.29+.71*sin(2.295f*v))+.004*u-.007*v;
    return p;
   };
   auto flex=[&](float x,float t){return bend(d+(.035+.049*d)*t+(x-.5f)*.056f);};
   patch(m,15,21,face,[&](float x,float t){
     float stem=exp(-powf(16.f*(x-.5f),2));
     return shade(chalk,tone*(1.f-.069f*cos(x*6.28)-.053*t+.087*stem));
   },flex);
   if(!layer){
    patch(m,3,14,[&](float x,float t){return face(.488+.019f*x,.81*t)+Z*.0018f;},[&](float,float){return silver;},[&](float x,float t){return flex(.488+.019f*x,.81*t);});
   }
  }
 }
}
void egret(Mesh&m){
 for(int s:{1,-1})flightFeathers(m,s);
 // Body, scapular plumes, and shallow S-shaped throat.
 Sweep torso{{
  {{0,-.367,-.003},.004,.003},{{0,-.29,.004},.048,.034},{{0,-.206,.009},.071,.063},{{0,-.096,.013},.093,.091},
  {{0,.031,.018},.102,.104},{{0,.141,.029},.089,.091},{{0,.209,.054},.055,.061},{{0,.235,.086},.025,.021}}};
 pipeSpline(m,torso,X,chalk,36,61,.007f);
 Sweep neck{{
  {{0,.137,.025},.071,.058},{{0,.202,.047},.061,.066},{{0,.239,.088},.043,.044},{{0,.213,.129},.035,.037},
  {{0,.166,.148},.03,.034},{{0,.143,.186},.028,.031},{{0,.17,.223},.025,.028},{{0,.228,.245},.031,.033},{{0,.286,.245},.031,.033}}};
 pipeSpline(m,neck,X,chalk,31,76,.008f);
 m.orb({0,.255,.249},{.045,.079,.044},chalk,30,18);
 for(int j=0;j<7;j++){
  float u=j/6.f;
  taper(m,{(u-.5)*.032,.229,.278},{(u-.5f)*.043,.178,.276},{(u-.5)*.094,.10+rr(-.04,.02),.243+rr(-.01,.01)},.004,.0006,j%2?chalk:silver,5,11);
 }
 for(int j=0;j<17;j++){
  float s=j/8.f-1.f;
  m.oval({.013*s,-.199,.035},{s*.088,-.414+.047*s*s,.042-.023*s*s},.014,.005,shade(silver,rr(.932,1.067)),11,10,X);
 }
 for(float s:{-1.f,1.f}){
  V a={s*.023,-.157,-.037},b={s*.041,-.339,-.068},e={s*.05,-.589,-.062};
  m.oval(a,b,.021,.022,silver,13,9);
  m.tube(a,b,.0074,black,13);
  m.orb(b,V(.009),black,13,9);
  m.frustum(b,e,.0067,.0049,black,10);
  for(int i=-1;i<=1;i++)taper(m,e,e-Y*.054+X*(.008*i),e-Y*(.106-.016*abs(i))+X*(.023*i)-Z*.017,.0036,.00088,M(CLOTH,0xb48b47),7);
  V a1={s*.0418,.279,.253};
  m.oval(a1-X*(s*.0035),{s*.014,.335,.245},.011,.012,M(CLOTH,0xcac057),12,8,Y);
  m.orb(a1,V(.0058,.0095,.0095),ochre,15,10);
  m.orb(a1+X*(s*.0033),V(.0055,.0067,.0067),M(PAINT,0x0c1216),13,10);
  m.orb(a1+V(.008*s,.002,.0017),V(.00137),M(LIGHT,0xffffff),9,7);
 }
 patch(m,27,19,[](float a,float t){
  float r=.0199f*(1.f-t*.97f);
  return V(r*cos(a*tau),.295f+.186*t,.248f-.013f*t+.96*r*sin(tau*a));
 },[](float a,float t){return shade(ochre,(a<.5f?1:.732)*(1.f-.364*smooth(8*t-6.89f)));});
}
int main(){
 Pack out("egretstudy");Mesh m(0,229,ACTOR);egret(m);
 V v(-6.79073,4.40995,.219692),f=unit(v),x=unit(cross(f,Z)),up=cross(x,f);
 float scale=1.0976;
 m.instance(Transform({350.61,291.85,7.42},x*scale,f*scale,up*scale),V(.974),3.f,{70.71f,8.1f/scale,6.9f,8.1f*6.9f});
 out.add(m);
}
