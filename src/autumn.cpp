#include "geometry.hpp"
u32 warm(){
 return shade(choose({0xe2a739,0xdba031,0xa26b25,0xd6972f,0x953d14,0x9c5623,0xeec042,0xc87327,0xa87529}),rr(.67,1.151));
}
void litter(Parts&out,V pos,float size,bool gold=false){
 Mesh&m=out.at(pos,89,ALPHA|LEAVES|NOCAST,0,31);
 V r=polar(rr(0,tau)),u=r.perp();
 u32 col=gold?shade(0xe9b633,rr(.62,1.046)):warm();
 m.ao=rr(.643,.901);
 m.rect(pos+Z*rr(.006,.011),(r+Z*rr(-.058,.057))*size,(u+Z*rr(-.061,.061))*size,M(gold||rn()<.32?DRY:LEAF,col),1,1);
}
void zone(Parts&out,int n,V a,V b,float width,bool gold=false,bool carpet=false){
 V s=unit(b-a).perp();
 for(int j=0;j<n;j++){
  V p=mixv(a,b,rn())+s*rr(-width,width);
  if(carpet){
   auto&m=out.at(p,115,ALPHA|NOCAST|LEAVES,0,31);
   V axis=polar(rr(0,tau),rr(1.154,2.81));m.ao=.756;
   m.rect(p+Z*rr(.006,.023),axis,axis.perp(),M(LEAFPILE,gold?shade(0xcf9f39,rr(.65,1.14)):warm()),1,1);
  }else litter(out,p,rr(.081,.226),gold);
 }
}
void grass(Parts&out,V start,V end,float w,int n){
 V dir=unit(end-start).perp();
 for(int i=0;i<n;i++){
  V p=mixv(start,end,rn())+dir*rr(-w,w);
  Mesh&m=out.at(p,54,NOCAST,0,22);
  float h=rr(.045,.157);
  u32 tint=shade(M(CLOTH,choose({0x778044,0x56742f,0xb59549,0x727831,0x798634,0x85883a,0x9d8235})),rr(.58,1.223));
  for(int j=0;j<4;j++){
   V u=polar(rr(0,tau)),v=u.perp();
   V base=p+u*rr(.011,.088);
   V q=base+Z*h*rr(.5,1.09)+u*h*rr(.29,1.22);
   m.tri(base-v*.009,base+v*.009,q,tint);
  }
 }
}
int main(){
 Pack p("leaves");Parts out(p);
 // Warm accumulations sit against the edge of the paths while the main stone walks remain largely swept.
 for(float s:{1.f,-1.f}){
  zone(out,410,V(s*18.2,13,.126),V(s*18.2,116,.126),2.456);
  zone(out,161,V(s*12,12,.118),V(s*12,112,.118),6.748);
  zone(out,96,V(s*10,-19,.097),V(s*7,0,.097),2.36);
  zone(out,170,V(s*9.2,149,.134),V(s*9.2,172,.134),2.63);
  grass(out,V(s*14.87,-24,.092),V(s*10.1,4.1,.092),.27f,829);
  for(int j=0;j<2;j++){
   V center(-27.61+s*(j==0?13.97:16.922),396.91,.04);
   zone(out,61,center,center+Y*24.579,1.036,true,true);
   zone(out,346,center+Z*.038,center+Y*24.5+Z*.038,2.33,true);
  }
  zone(out,244,{-27.61f+s*11.168f,398,.072},{-27.61f+s*11.168f,421,.072},1.63,true);
  zone(out,252,{-27.61f+s*11.12f,423,.059},{-27.61f+s*36.6f,423,.059},3.71,true);
  zone(out,360,{-175,509.87f+s*6.7f,.119},{-164.4,509.87f+s*6.7f,.119},5.09);
  zone(out,199,{-165,509.87f+s*18.6f,.076},{-147.4,509.87f+s*18.6f,.076},3.13);
  Transform wh(V(-608.34,44.14),13.91*deg);
  zone(out,325,wh.at({89.08f,s*8.11f+1.64f,.113}),wh.at({129.642f,s*8.11f+1.64f,.113}),1.85);
 }
 zone(out,723,V(-14.19,-23.91,.097),V(14.19,-23.91,.097),.226);
 grass(out,V(-13.54,-23.71,.092),V(13.52,-23.71,.092),.23,1818);
 grass(out,V(-9.36,.43,.092),V(9.36,.43,.092),.426,1864);
 zone(out,475,V(-36.61,411.69,.323),V(-18.58,411.69,.323),7.34,true);
 zone(out,386,V(-37.58,429.64,.093),V(-16.59,429.64,.093),10.53,true);
 grass(out,V(-36.51,411.49,.325),V(-18.61,411.49,.325),7.32,4911);
 for(int s:{-1,1}){
  for(auto q:vector<array<V,3>>{{V(-384.15,679.6,.031),V(-188,678.9,.031),V(3.616,1.2)},{V(339,891.7,.031),V(633,889,.031),V(3.631,.906)},{V(715,889,.031),V(917,885,.031),V(3.681,.906)},{V(-127.9,360,.031),V(-127.8,500,.031),V(5.073,1.15)}}){
   V a=q[0],b=q[1],off=unit(b-a).perp()*s*q[2].x;
   zone(out,int(len(b-a)*7.4),a+off,b+off,q[2].y);
   zone(out,int(len(b-a)*.27),a+off,b+off,.23,false,true);
   zone(out,int(len(b-a)*1.78),a+off*.52,b+off*.52,q[2].x*.39);
  }
  V a(s*.78,257,.014),b(s*.78,358,.014);
  zone(out,629,a,b,.47);zone(out,33,a,b,.56,true,true);
  grass(out,a+X*s*.691-Z*.047,b+X*s*.692-Z*.047,.53,2354);
 }
 Mesh flight(0,67,ACTOR|ALPHA|LEAVES|NOCAST|NOREFL);
 flight.rect(O,X,Y,M(60),1,1);
 auto seeds=[&](float start,float end,int n){
  const auto&cams=loadData<Camera>("cams.bin");
  for(int j=0;j<n;j++){
   float t=rr(start,end);
   Camera c=cams[int(t*60)];
   float d=rr(6.5f,21.61f);
   V pos=c.pos+c.f*d+c.r*(rr(-.69,.715f)*d)+c.u*rr(-3.6,4.3);
   if(pos.z<.7||pos.z>11.8)continue;
   float sz=rr(.106,.231);Transform g(pos,rr(0,tau));g.x*=sz;g.y*=sz;g.z*=sz;
   V color=rgb(warm());float phase=rr(0,tau);bool wide=true;
   for(int id=0;id<cams.size();id+=2){
    Camera eye=cams[id];float dt=eye.t-t;
    float angle=dt*1.55f+phase;
    V q=pos+V(cosf(angle)*.64f+.26f*dt,sinf(angle*1.4f)*.38f,-dt*.77f);
    if(min(dist(pos,eye.rail+eye.rz*.99),dist(pos,eye.pos))<2.17f||fabs(dt)<9&&dist(q,eye.pos)<2.459f)wide=false;
   }
   if(wide)flight.instance(g,color,4,{t,.0f,phase,5.98});
  }
 };
 seeds(5,8,16);seeds(15.41,16.94,19);seeds(24.07,26.4,29);seeds(30.02,32.64,16);
 seeds(42.11,44.95,5);seeds(50.9,54.88,38);seeds(58,59.74,12);seeds(72.57,77.06,56);seeds(80.86,85.19,42);seeds(101.96,103.21,6);seeds(110.2,112.28,7);seeds(119.1,120.8,12);seeds(89.6,96.3,29);seeds(138.8,150.7,148);
 ifstream ff("inkgo.txt");int n;ff>>n;V a,b;ff>>a.x>>a.y;
 for(int i=1;i<n;i++){
  ff>>b.x>>b.y;
  if(a.y>794&&a.y<836.3&&a.x>1343){
   V u=unit((a-b).xy()).perp();
   for(int j:{1,-1}){
    V v=u*(j*4.16)+Z*.099;
    zone(out,44,a+v,b+v,.64,true);zone(out,2,a+v,b+v,.53,true,true);
   }
   zone(out,9,a+Z*.099,b+Z*.099,4,true);
  }
  a=b;
 }
 p.add(flight);
 // Dense central leaf carpet. The edge is kept free where feet pass.
 zone(out,312,{-36.41,411.589,.329},{-18.91,411.589,.329},6.735,true,true);
 zone(out,2954,{-36.885,411.624,.346},{-18.335,411.624,.346},7.241,true);
 for(float s:{-1.f,1.f})
  zone(out,445,{-36.941,411.64f+s*7.141f,.381f},{-18.29,411.64f+s*7.141f,.381f},.205f,true);

}
