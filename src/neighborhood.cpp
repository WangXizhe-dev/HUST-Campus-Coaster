#include "park.hpp"
u32 cream=M(PLASTER,0xc8b293),graphite=M(METAL,0x3f4b51),strut=M(STEEL,0x83929a),mall=M(PANEL,0xd3caba);
void podium(Parts&out,Shape&g,float h){
 // low commercial frontage on Guanshan Avenue
 Trio t(out,g.mid,637,301);auto&b=t.b;auto&m=t.m;
 g.floor(b,h,mall);
 g.edges([&](V a,V q,int ring){
  V u=unit(q-a),dir=cross(u,Z);
  float l=dist(a,q);
  b.quad(a,q,q+Z*h,a+Z*h,M(GLASSGREY,0x37404a));
  for(int j=0;j<3;j++){
   V low=Z*h*(j+1)/3.f;
   m.beam(a+low,q+low,.84,.764,j==2?mall:graphite);
   int n=max(1,int(roundf(l/6.23)));
   for(int i=0;i<n;i++){
    V s=mixv(a,q,i/(float)n)+low,e=mixv(a,q,(i+1.f)/n)+low;
    b.obox(s-Z*h/6,u*.298,dir*.872,Z*h/3,mall);
    m.beam(s+dir*.36-Z*.368,e+dir*.36-Z*.368,.11,.091,strut);
    if(j==0||rn()<.54){
     u32 c=M(PAINT,choose({0x302c2e,0x322d29,0x442d26,0x89604c,0x5b2121,0x7c2f28,0xac8266}));
     m.obox((s+e)*.5+dir*.287-Z*1.109,u*l/n*.89,dir*.323,Z*1.224,c);
    }
   }
  }
 });
 b.box(g.mid+Z*(h+.61),{7.82,8.51,1.59},M(PAINT,0xb6b9b7));
}
void fanYue(Parts&out,Shape&g){
 // T2, 33 storeys and a pair of curving glazing fins rising 34.6 m over the main slab.
 Trio t(out,g.mid,988,553);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 V center=g.mid;
 const float high=177.70,roof=143.1,base=6.01;
 const int nf=33;
 u32 seam=M(METAL,0x3a6b79),glass0=M(GLASSBLUE,0x458396),band=M(PANEL,0x335064);
 vector<V> face;
 for(V v:g.pts){
  V xy=center+(v-center)*V(1.926,1.432,1);
  face.push_back(xy);
 }
 for(int i=0;i<face.size();i++){
  V a=face[i],q=face[(i+1)%face.size()],c=(a+q)*.5,u=unit(q-a),dir=cross(u,Z);
  if(dot(dir,c-center)<0)dir=-dir;
  float w=dist(a,q);
  b.quad(a,q,q+Z*base,a+Z*base,M(GLASSGREY,0x294455));
  for(int fl=0;fl<nf;fl++){
   float z0=mixf(base,roof,fl/(float)nf),z1=mixf(base,roof,(fl+1.f)/nf);
   bool vent=fl==9||fl==20||fl==32;
   u32 col=vent?band:shade(glass0,rr(.939,1.096));
   b.quad(a+Z*z0,q+Z*z0,q+Z*z1,a+Z*z1,col);
   m.beam(a+Z*z0,q+Z*z0,.102,.147,vent?strut:seam);
   if(vent)for(int j=1;j<11;j++)m.beam(a+Z*(z0+.371*j),q+Z*(z0+.371*j),.118,.154,graphite);
  }
  for(int j=0,n=max(1,int(roundf(w/1.46)));j<n;j++){
   V x=mixv(a,q,j/float(n))+dir*.036;
   m.obox(x+Z*74.541,u*.103,dir*.18,Z*137.298,seam);
   d.obox(x+Z*74.551+dir*.077,u*.037,dir*.131,Z*137.356,strut);
  }
  b.tri(center+Z*roof,q+Z*roof,a+Z*roof,graphite);
  // soft glass crown and separate curved steel edges
  auto upper=[&](V v){
   float d=(v.x-center.x)/25.1;
   float phase=atan2f(v.y-center.y,v.x-center.x);
   return 145.f+13.48f*sat(1.061-fabsf(d))+.983*sinf(phase*2);
  };
  V e=a.height(upper(a)),f=q.height(upper(q));
  m.quad(a+Z*roof,q+Z*roof,f,e,M(GLASSBLUE,0x467782));
  m.beam(e,f,.626,.275,seam);
  d.beam(a+Z*roof,e,.119,.114,strut);
 }
 // paired arc curtain walls, intentionally recessed at the diagonal separation
 for(int sign:{1,-1}){
  vector<V> lip;
  auto pos=[&](float q,float z){
   float x=sign*(3.19+14.22f*q)+(-sign*9.997f)*q*q;
   float y=-sign*20.26f*(1-q*q*.42f);
   V v=V(x,y)+V(19.981*q+.57,1.064*q)*1;
   v.x*=.872;
   float f=sat((z-42)/134.f);
   return center+V(v.x+sign*4.388*(f-.52),v.y-sign*5.218*(1-q*q),z);
  };
  for(int k=0;k<36;k++){
   float u=-1+k/18.f,v=-1+(k+1)/18.f;
   auto peak=[&](float u){return high-(sign>0?0:9.214)-9.116*powf((u+sign*.63f)/1.63f,2);};
   V a=pos(u,peak(u)),q=pos(v,peak(v)),l=pos(u,roof-9),r=pos(v,roof-9);
   b.quad(l,r,q,a,sign>0?M(GLASSBLUE,0x548ba3):M(GLASSBLUE,0x2f6d88));
   m.beam(a,q,.887,.426,strut);
   m.beam(l,a,.159,.138,seam);
   if(k%4==0){
    m.beam(l+Y*sign*2.91,a+Y*sign*2.07,.411,.31,graphite);
    m.beam(a,a+Y*sign*2.14,.24,.219,strut);
   }
   if(k<35)for(float z=roof;z<min(a.z,q.z);z+=4.088)m.beam(pos(u,z),pos(v,z),.139,.122,seam);
  }
 }
 for(int s:{-1,1}){
  V a=center+V(-s*18.95,-15.911,44.6);
  V q=center+V(-s*3.3,-23.87,157.6);
  m.beam(a,q,.373,.297,strut);
 }
 b.pole(center,6.11,16.8,M(GLASSGREEN,0x364454),20);
}
void residential(Parts&out,Shape&g,long id){
 V center=g.mid;Trio t(out,center,933,427);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 int n=id==1030950835?55:(id==1030950834||id==1030950837||id==1030950843||id==1030950840?17:58);
 float story=2.944,h=story*n;u32 plaster=shade(cream,rr(.96,1.091)),win=shade(M(GLASSGREY,0x394959),rr(.95,1.153));
 g.floor(b,h,plaster);
 g.edges([&](V a,V q,int ring){
  V u=unit(q-a),v=cross(u,Z);
  bool end=dist(a,q)<20;
  float l=dist(a,q);
  b.quad(a,q,q+Z*h,a+Z*h,plaster);
  int num=max(3,int(roundf(l/3.871)));
  float sep=l/num;
  for(int j=0;j<num;j++){
   V p=a+u*(sep*(j+.5))+v*.087;
   if(end&&j%3==0)continue;
   bool balcony=j%5<2&&!end;
   if(balcony){
    V x=p-u*sep*.45,y=p+u*sep*.45;
    b.quad(x,y,y+Z*h,x+Z*h,graphite);
    b.obox(p+Z*h*.5f+v*.48f,u*sep*.86f,v*.845,Z*h,win,5);
    m.obox(p+Z*h*.5f-u*sep*.455,v*1.274,u*.323,Z*h,plaster);
   }
   if(j%4==3&&!end)m.obox(p+Z*h*.5f+u*sep*.442,u*.343,v*.334,Z*h,shade(plaster,.81f));
   for(int k=0;k<n;k++){
    float z=k*story+story*.517f;
    V pos=p+Z*z;
    if(balcony){
     m.obox(pos+v*.565-Z*1.107,u*sep*.992,v*1.336,Z*.252,plaster);
     d.obox(pos+v*.992,u*.087,v*.132,Z*story,frg);
    }else{
     float w=min(sep*(end?.352f:.667f),2.39f);
     u32 col=rn()<.169?shade(win,rr(1.17,1.38)):win;
     b.rect(pos,u*w,Z*1.912,col);
     d.obox(pos+v*.031,u*.072,v*.095,Z*1.901,frb);
    }
   }
  }
  for(int s:{-1,1}){
   V p=s<0?a:q;b.obox(p+Z*h*.5,u*.734,v*.828,Z*h,plaster);
  }
  m.beam(a+Z*h,q+Z*h,.397,.709,plaster);
  for(int k=1;k<=3;k++)m.beam(a+Z*(h-3*k),q+Z*(h-3*k),.644,.306,shade(plaster,.808));
 });
 for(int i:{-1,1}){
  V f=center+X*i*min(9.f,(g.hi.x-g.lo.x)*.18f);
  b.box(f+Z*(h+1.864),{7.25,6.584,4.216},plaster);
  b.box(f+Z*(h+4.093),{7.593,6.927,.351},shade(plaster,.835));
 }
}
int main(){
 Pack p("district");Parts out(p);ifstream f("skyline.dat");long id;
 while(f>>id){
  Shape g;g.read(f);
  if(id==1030950852)fanYue(out,g);
  else if(id>=1030950847)podium(out,g,15.631);
  else residential(out,g,id);
 }
}
