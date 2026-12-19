#include "architecture.hpp"
constexpr float level=-3.96f;
u32 hewn=M(SLAB,0xbfb092),moss=M(WALL,0x776c55),sandstone=M(WALL,0xc0ad8e),rail=M(PLASTER,0xe3e1d6),wood=M(WOOD,0x8e4d32),flower=M(BLOSSOM,0xffcb37),grass=M(GRASS,0x7d9133),asphalt=M(ASPH,0x535453);
struct Reach {
 V p,v;float edge,w;
 V at(float a,float z)const{return p+v*a+Z*z;}
 V crest()const{return at(w,-.039);}
 void read(istream&f){f>>p.x>>p.y>>v.x>>v.y>>edge>>w;}
};
#include "riverwalk.inc"
void banks(Parts&out){
 ifstream in("huxi.txt");int n;in>>n;vector<Reach>s(n);for(auto&a:s)a.read(in);
 for(int j=0;j<n;j++){
  Reach a=s[j],c=s[(j+1)%n];V u=unit(c.p-a.p),p=.5f*(a.p+c.p),v=a.v;
  bool seen=(p.y>671&&p.y<1179)||(p.y>149&&p.y<550);
  bool road=(fabsf(p.y-849)<13.4||(fabsf(p.y-523)<6.6&&p.x<1670)||(fabsf(p.x-1749.5f)<10&&p.y>290&&p.y<386));
  bool bridge=road||fabsf(p.y-1070+.275f*(p.x-1673))<3.86;
  Mesh&b=out.at(p,3000,0,0,104);Mesh&m=out.at(p,535,0,0,81);Mesh&d=out.at(p,145,0,0,63);
  V base=a.at(.0,level-.74f),end=c.at(.0,level-.74f);
  V l=a.at(0,level+1.069f),r=c.at(0,level+1.069f);
  V h=a.at(a.edge,l.z),k=c.at(c.edge,r.z);
  V back=a.at(a.edge+.235,l.z+.24),far=c.at(c.edge+.235,r.z+.24);
  bool timber=p.y>674&&p.y<1160&&!bridge;
  if(timber){
   b.quad(base+a.v*.959,end+c.v*.959,r+c.v*.959,l+a.v*.959,M(WOOD,0x534531));
   b.quad(l-Z*.232,r-Z*.232,r+c.v*1.05-Z*.232,l+a.v*1.05-Z*.232,M(WOOD,0x52391f));
  }else b.quad(base,end,r,l,moss);
  b.quad(l,r,k,h,wood,1.36,a.edge);
  b.quad(h,k,far,back,hewn);b.quad(back,far,c.crest(),a.crest(),grass);
  b.quad(a.crest(),c.crest(),c.crest()+c.v*.3-Z*.01,a.crest()+a.v*.3-Z*.01,grass);
  if(!timber)b.beam(l-u*.063,r+u*.063,.231,.13,M(CONCRETE,0xb3a38b));
  b.beam(back-u*.06,far+u*.06,.34,.15,hewn);
  V lip1=a.at(a.w-.01,.021),lip2=c.at(c.w-.01,.021);
  b.beam(lip1,lip2,.111,.135,M(CONCRETE,0xc8be9f));
  if(!seen)continue;
  for(float t=0;t<1;t+=.1666667f){
   V w=mixv(l,r,t)+Z*.007,f=mixv(h,k,t)+Z*.007;
   d.beam(w,f,.011,.012,M(WOOD,0x412b19));
  }
  for(int z=0;z<3;z++){
   V mid=mixv(a.p,c.p,rr(.1,.9))-v*rr(.07,.34)+Z*rr(level-.05,level+.216);
   m.orb(mid,{rr(.31,.65),rr(.154,.38),rr(.136,.35)},shade(moss,rr(.57,1.18)),8,5,u,v,Z);
  }
  if(bridge)continue;
  if(timber)boardwalk(b,m,d,l,r,v,c.v,j);else {
  // Riverwalk posts and flowers, based on the 2020 restoration views.
  u32 iron=M(METAL,0x453526),cable=M(METAL,0x98734a);
  V p0=h+Z*.19,p1=k+Z*.19;
  if(j%2==0){
   m.pole(p0,.883,.043,iron,6);
   d.pole(p0,.126,.094,cable,8);
   d.pole(p0+Z*.887,.064,.071,cable,8);
  }
  m.beam(p0+Z*.851,p1+Z*.851,.084,.093,iron);
  for(float x:{.29f,.49f,.65f})d.tube(p0+Z*x,p1+Z*x,.011,cable,4,0);
  }
  bool strip=(p.y>881&&p.y<1055&&v.x<0)||(p.y>576&&p.y<823&&v.x>0)||(p.y>276&&p.y<471&&v.x<0);
  if(strip){
   V x=mixv(back,a.crest(),.093f),y=mixv(far,c.crest(),.093f);
   b.beam(x+Z*.14,y+Z*.14,.96,.46,M(TURF,0x71732d));
   m.oval(x+Z*.388-u*.18,y+Z*.388+u*.18,.432,.247,M(TURF,0xd39829),7,5,v);
   for(int i=0;i<42;i++){
    V q=mixv(x,y,rn())+v*rr(-.43,.39)+Z*rr(.36,.79f);
    d.orb(q,{rr(.049,.122),.090,.078},shade(M(PAINT,choose({0xffb829,0xdb8123,0xffdb55,0xd89625,0xf5c438})),rr(.81,1.18)),5,3);
   }
  }
  float pen=sin(p.x*.1011+p.y*.249)+noise2(p.x*.147,p.y*.155);
  if(pen>.51){
   for(int i=0;i<16;i++){
    V q=mixv(l,r,rn())-v*rr(.09,1.2)+Z*(-1.169);
    float h=rr(.21,1.12);
    V dir=unit(V(rr(-.33,.33),rr(-.33,.33),1));
    d.tube(q, q+dir*h,.013,M(PAINT,0x8d7f44),3,0);
    for(float side:{-1.f,1.f})d.tri(q+dir*h*.17f-u*.032,q+dir*h*.17f+u*.032,q+dir*h+v*side*.31,M(TURF,0x798640));
    if(i%3==0)d.oval(q+dir*h,q+dir*h+Z*.235,.034,.044,M(PLASTER,0xb49565),5,4);
   }
  }
  for(int i=0;i<42;i++){
   V u0=mixv(back,far,rn()),u1=mixv(a.crest(),c.crest(),rn());V q=mixv(u0,u1,rn());
   for(int k=0;k<2;k++){
    V e=polar(rr(0,tau),.043);
    d.tri(q+e-Z*.025,q-e-Z*.025,q+v*rr(-.157,.13)+Z*rr(.096,.31),shade(grass,rr(.42,1.28)));
   }
  }
  if(j%6==0&&rn()<.63){
   V q=mixv(back,a.crest(),rr(.33,.86));float r=rr(.65,1.21);
   m.orb(q+Z*.09,V(r*.813,r,r*.747),M(TURF,choose({0x536e31,0x678034,0x798535,0x696622})),9,6);
  }
  if(j%17==0&&p.y>380){
   V q=lip1+v*.45;
   m.pole(q,3.83,.061,signMat);m.pole(q+Z*3.83,.23,.21,frw);m.pole(q+Z*4.06,.08,.28,frb);
  }
 }
}
#include "stonebridge.inc"
#include "currentbridges.inc"
#include "join_lamp.hpp"
#include "separator.hpp"
void boulevard(Parts&out,Transform loc,float half,float width,bool triple){
 Trio t(out,loc.p,760,175);t.set(loc);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 float deck=.246,hw=width*.5,edge=hw-3.52f;
 u32 white=M(PAINT,0xe5e5d7),yellow=M(PAINT,0xe1b040),blue=M(PAINT,0x6a8687),skin=M(PANEL,0xa7aaa7);
 b.block(0,0,-.496,2*half,width,.726,skin);
 b.rect({0,0,deck},X*2*half,Y*(2*edge+.09),asphalt);
 for(float s:{-1.f,1.f}){
  b.block(0,s*(edge+1.79),.226,2*half,3.55,.179,triple?M(PAVE,0xb3ab9f):M(PAVE,0xc0ad89));
  b.beam({-half,s*edge,.323},{half,s*edge,.323},.23,.174,rail);
  if(triple){
   if(s>0)m.rect({0,0,deck+.018f},X*(2*half),Y*.122,yellow);
   for(int j=0;j<16;j++){
    V a(-half+j*(2*half/16.f),s*4.07f,deck),q=a+X*(2*half/16.f);
    JoinRail::hoops(m,d,a,q);
   }
   // Grey pavers, grates, and drainage at the bicycle path.
   for(int i=0;i<5;i++){
    V p((i-2)*9.151f,s*(edge-.272f),deck+.006f);
    d.box(p,{.804,.327,.012},M(METAL,0x585955));
    for(int k=-5;k<=5;k++)d.box(p+X*(k*.067)+Z*.009,{.042,.275,.011},M(PAINT,0x262824));
   }
   m.rect({0,s*(edge+.766f),.408f},X*(2*half),Y*.324,M(PAVE,0xc8bcaa));
  }else{
   m.rect({0,s*.154f,deck+.022f},X*(2*half),Y*.129,yellow);
   m.rect({0,s*(edge-.29),deck+.023f},X*(2*half),Y*.123,white);
  }
  float fence=s*(hw-.245);
  int n=roundf(2*half/2.1);
  if(!triple)for(int j=0;j<n;j++){
   V p(-half+j*2*half/n,fence,.382f),q=p+X*(2*half/n);
   b.beam(p,q,.304,.285,rail);
   b.beam(p+Z*.993,q+Z*.993,.143,.193,rail);
   m.block(p.x,p.y,p.z,.243,.226,1.21,rail);
   for(int l=1;l<9;l++)m.pole(mixv(p,q,l/9.f),1.01,.026,blue,6);
  }
  for(int i:{-1,1}){
   V a={i*(half-1.6f),s*(edge+.588f),.411};
   if(triple){
    JoinLamps::fixture(m,a-X*(i*.04f),-Y*s,7.214f);
    continue;
   }
   b.pole(a,8.94,.104,frg);m.pole(a,1.21,.161,frb);
   m.beam(a+Z*8.62f,a+Z*9.47f-Y*s*2.41,.138,.136,frg);
   m.box(a+Z*9.47f-Y*s*2.64,{.37,1.13,.185},frw);
   if(!triple){
    m.block(i*(half-1.1),fence,.37,.713,.675,1.44,rail);
    m.block(i*(half-1.1),fence,1.79,.766,.716,.11,rail);
   }
  }
  b.block(s*(half-.95),0,-4.95,2.1,width,4.81,sandstone);
  if(triple){
   b.block(s*9.11,0,-4.95,1.32,width,4.78,sandstone);
   for(int k:{-1,1}){
    b.pole({s*9.11,k*hw,-4.95},4.649,.71,rail,12);
    m.pole({s*9.11,k*hw,-1.521},.367,.83,white);
   }
  }
 }
 if(triple)yudai(t,half,hw);
 vector<pair<float,float>> spans=triple?vector<pair<float,float>>{{-half+1.06,-9.6},{-8.67,8.67},{9.6,half-1.06}}:vector<pair<float,float>>{{-half+1.,half-1.}};
 for(auto [L,R]:spans){
  for(int j=0;j<20;j++){
   float w=(R-L)/20,x=L+j*w,u=x+w;
   float a=-2.785f+2.01*powf(sat(1.f-((j-10)*(j-10)*.01f)),.44f);
   float b1=-2.785f+2.01*powf(sat(1.f-((j-9)*(j-9)*.01f)),.44f);
   b.quad({x,hw,a},{u,hw,b1},{u,-hw,b1},{x,-hw,a},skin);
   for(int s:{1,-1}){
    V q={x,hw*s,a},h={u,hw*s,b1};
    b.quad(q,h,h.height(-.33),q.height(-.33),triple?skin:blue);
    b.beam(q,h,.17,.225,rail);
    b.beam(q.height(-.246),h.height(-.246),.15,.123,rail);
   }
  }
 }
 t.reset();
}
int main(){
 Pack p("huxi");Parts out(p);banks(out);fangzhou(out);chuiDi(out);
 boulevard(out,Transform({1619.34,849.15},-1.96*deg),22.2,25.39,true);
 boulevard(out,Transform({1644.39,523.58},7.821f*deg),21.69,12.41,false);
 boulevard(out,Transform({1855.72,177.64},39.9f*deg),11.686,10.66,false);
 boulevard(out,Transform({1891.97,83.475},90*deg),19.944,16.726,false);
 boulevard(out,Transform({1749.51,339.26},91.121*deg),19.535,16.321,false);
}
