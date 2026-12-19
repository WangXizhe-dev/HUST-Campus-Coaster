// Hand-built botanical study for the making-of. Photo: 彭利华, 独自绽放, HUST.
#include "detail.hpp"
V P(float x,float y,float depth){return V(x-300,depth,300-y)/100;}
Node twig(float x,float y,float depth,float width){return Node(P(x,y,depth),width*.01f);}
void branches(Mesh&m){
 auto branch=[&](vector<Node> nodes,u32 mat,int n,int k,float ridges){
  Sweep sw{nodes};
  pipeSpline(m,sw,Y,mat,n,k,ridges);
  m.orb(nodes.back().p,V(nodes.back().r),mat,11,8);
  for(int j=0;j<k*1.6f;j++){
   float t=rn(),a=rn()*tau;Node d=sw.at(t);
   V z=sw.tangent(t),x=unit(cross(z,Y)),y=cross(z,x),tang=x*sin(a)+y*cos(a);
   float r=d.r*rr(.018,.19);if(r<.0026)continue;
   u32 c=shade(mat,rr(.65,1.77));
   V surf=d.p+tang*d.r*rr(.93,1.061);
   m.orb(surf,{r,.67*r,rr(.65,2.77)*r},c,6,4,cross(z,tang),tang,z);
  }
 };
 u32 bark=M(BARK,0x312c27);
 branch({twig(326,711,10,14),twig(343,632,4,13),twig(396,551,2,12),twig(416,523,0,10),twig(420,467,4,9),twig(426,422,2,10),
        twig(408,401,4,7.8),twig(378,365,7,7),twig(341,343,10,7.1),twig(313,335,11,8.2),twig(287,338,11,8),twig(237,326,12,8),twig(187,313,22,6.65),twig(153,294,28,6.92),twig(148,292,32,1)},bark,46,242,.157);
 branch({twig(420,434,2,9),twig(428,421,2,8),twig(453,397,-4,5),twig(457,382,-8,2)},bark,29,77,.18);
 branch({twig(279,335,12,8),twig(303,310,4,5),twig(307,301,0,4),twig(300,288,-2,4.2),twig(267,273,0,4.1),twig(233,259,1,3.8),twig(216,232,3,3.75),twig(202,189,19,3.5),twig(190,178,25,3.65),twig(210,176,32,3.4),twig(239,193,35,3.86),twig(246,175,38,3.85),twig(253,155,41,.63)},M(BARK,0x161310),36,175,.09);
 branch({twig(212,222,11,2.7),twig(194,197,17,2.1),twig(187,179,25,.75)},bark,18,28,.125);
 branch({twig(319,339,10,4.6),twig(316,336,-1,4.6),twig(316,329,-14,5.1)},bark,16,24,.172);
 branch({twig(309,313,13,5.1),twig(304,291,-3,6.3),twig(304,277,-13,4.6)},bark,16,21,.11);
 for(V v:{P(253,155,41),P(454,378,-7),P(210,211,12),P(226,261,-3)}){
  m.orb(v,V(.017,.014,.033),M(BARK,0x714532));
  m.orb(v+V(.005,-.004,.022),V(.009,.010,.018),M(GOLD,0x8e5712));
 }
}
void blossom(Mesh&m,V c,V N,float r,float phi,bool back){
 N=unit(N);V U=unit(cross(Z,N)),W=unit(cross(N,U));
 auto axial=[&](float a){return U*cos(a)+W*sin(a);};
 for(int j=0;j<5;j++){
   float a=phi+j*tau/5.f;
   V base=c-N*r*.18,tip=base+(axial(a)*.447+N*.074)*r;
   m.oval(base,tip,.135*r,.083*r,M(CLOTH,0x7d6234),13,7,axial(a+1.57));
 }
 // Longitudinal channels and a tiny fold on the outer lip are cut into each blade.
 for(int i=0;i<2;++i){
  int petals=5;
  for(int j=0;j<petals;j++){
   float q=phi+j*tau/petals+i*(PI/petals+.076)+rr(-.087,.089);
   float L=r*(i?.878f:1)*rr(.932,1.058), curl=(i?.335f:.115f)+rr(-.153,.143);
   float wide=rr(.485,.561),lift=rr(-.162,.184),roll=rr(.32,1.514);
   V along=axial(q),side=axial(q+PI*.5);
   float irregular=rr(-1.3,1.3);
   auto blade=[&](float u,float v){
     float f=sinf(PI*(u-.5f));
     float w=wide*(.045f+.93f*sin(pow(v,1.37f)*2.141f));
     float end=1-.217f*(1.f-sqrtf(max(0.f,1.f-f*f)))*pow(v,2.1f)-pow(sin(f*5+roll),2)*.009f*pow(v,6.f);
     float length=v*end+.015*sin(v*5.012+roll);
     float fold=.1634f*sin(PI*v)*f*f+.049f*v*pow(abs(f),5)+.026*v*sin(f*6+roll+2*v)+.023*v*sin(f*12+lift+v*1.8);
     float z=-.130f+.101f*i+curl*v+.224f*v*v-.093*sin(PI*v)+lift*f*v;
     z+=fold+.0048*sin(37*f+1.96*sin(10*f+v+irregular))*pow(v,1.44f);
     z+=.061*pow(v,3.1)*cos(f*2.15+roll);
     return c+L*(along*(length+.043f)+side*(w*f+.045f*irregular*v*v)+N*z);
   };
   u32 pale=choose({0xfff9e5,0xfcfdf5,0xf5f2e7,0xfefefa,0xf7fbf6});
   patch(m,43,43,blade,[&](float u,float v){
     return M(PLASTER,blend(back?0xf6bb32:0xdd7312,pale,smooth((v+.04)*2.39f)));
   });
  }
 }
 m.orb(c+N*.018,V(r*.24,r*.23,r*.113),M(CLOTH,back?0xdd9905:0x8f3011),23,9,U,W,N);
 for(int j=0;j<13;j++){
  float a=j*tau/13;
  V p=c+(N*.093+axial(a)*.18)*r;
  m.oval(c,p,.014,.014,M(CLOTH,0x914017),7,4,axial(a+.81));
 }
 for(int j=0;j<(back?34:44);j++){
   float a=2.39996323f*j+.238f,fa=sqrtf((j+.72f)/(back?34.f:44.f));
   V ray=axial(a),right=axial(a+PI*.5);
   V base=c+(N*.052+ray*(.045+fa*.113))*r;
   V tip=c+(N*((back?.66:.553)+rr(-.197,.248))+ray*(.52f*fa+rr(-.096,.105))+right*rr(-.071,.071))*r;
   V bend=mixv(base,tip,.51f)-ray*r*rr(.018,.16)+right*r*rr(-.088,.077)+N*r*rr(.05,.13);
   u32 tint=back?0xffdb64:choose({0xfff9ef,0xf8e8b6,0xfffcf3,0xe3f6f7});
   taper(m,base,bend,tip,r*rr(.011,.017),r*.0064,M(CLOTH,tint),7,10);
   V stem=unit(tip-bend),across=unit(cross(stem,right)),tangent=cross(stem,across);
   u32 pollen=choose({0xdb9211,0xc96a06,0xebb31a,0x713008,0xf8c12a,0xbc8c03});
   for(float w:{-.011f,.011f}){
    m.orb(tip+r*w*across,V(.0136,.028,.018)*r,M(GOLD,pollen),9,6,across,tangent,stem);
    for(int z=0;z<5;z++){
      float b=rn()*tau;
      V g=tip+r*(across*w+tangent*rr(-.018,.018)+(.013f*cos(b))*across+.0162f*sin(b)*stem);
      m.orb(g,V(.0047*r),M(GOLD,0xffcf4f),4,3);
    }
   }
 }
}
int main(){
 Pack out("blossom");Mesh m;
 branches(m);out.add(m);
 blossom(m,P(304,276,-19),{-.276,-.824,.657},.574,.535,false);out.add(m);
 blossom(m,P(316,334,-16),{-.356,-.538,-.817},.432,1.182,true);out.add(m);
}
