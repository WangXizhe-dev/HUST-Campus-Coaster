#pragma once
#include "architecture.hpp"
void car(Pack& b){
 Mesh m(0,20000,TRAIN|NOCAST|NOREFL);
 const u32 red=M(ENAMEL,0x851917),ruby=M(ENAMEL,0x9b251b),plum=M(ENAMEL,0x470f11);
 const u32 rim=M(LEATHER,0x211c1c),ox=M(LEATHER,0x301e1e),brass=M(GOLD,0xe29847),inlay=M(GOLD,0xffd989);
 const u32 welt=M(LEATHER,0x963c2b),ebony=M(LEATHER,0x10141b),well=M(DARKIRON,0x18202a);
 auto contour=[](float s){return V(s*.552f,1.392f-.108f*s*s,.168f+.094f*powf(fabs(s),2.3));};
 auto face=[](V p,float y,float z){return p+V(0,y,z);};
 // Section of the rolled nose, painted return, twin brass inlays and stitched padding.
 vector<V> profile={{0,0,-.309},{0,-.124,-.18},{0,-.131,-.161},{0,-.134,-.143},{0,-.131,-.127},{0,-.117,-.114},{0,-.028,-.025},{0,-.014,-.011},{0,0,0},{0,.024,.013},{0,.047,.017},{0,.077,.014},{0,.121,-.003},{0,.123,-.004},{0,.154,-.031},{0,.179,-.076},{0,.189,-.139},{0,.182,-.287}};
 u32 color[]={well,rim,ox,ox,rim,red,plum,brass,ruby,ruby,red,red,inlay,red,red,red,plum};
 vector<V> top,lower,outer,piping,stitch;
 int n=84;
 for(int j=0;j<=n;j++){
  float s=-1+2.f*j/n;
  V p=contour(s);
  top.push_back(p+V(0,-.002,.002));
  lower.push_back(p+V(0,-.104,-.098));
  outer.push_back(p+V(0,.134,-.011));
  piping.push_back(p+V(0,-.123,-.119));
  stitch.push_back(p+V(0,-.136,-.145));
  if(j==n)break;
  V q=contour(s+2.f/n);
  for(int i=0;i<int(profile.size())-1;i++){
   V a=profile[i],b=profile[i+1];
   m.quad(p+a,q+a,q+b,p+b,color[i],.014f,len(b-a),j*.014f,0);
  }
  m.quad(p+Z*.012+Y*.037,q+Z*.012+Y*.037,q+Z*.018+Y*.046,p+Z*.018+Y*.046,brass);
  m.quad(p+profile[0],q+profile[0],{q.x,.12,.037},{p.x,.12,.037},ebony);
  m.quad(p+profile[0],q+profile[0],q+profile.back(),p+profile.back(),well);
 }
 m.curve(top,.007f,brass,12);m.curve(outer,.0038f,inlay,8);
 m.curve(lower,.0042f,brass,8);m.curve(piping,.0042f,welt,8);
 for(int j=0;j<n;j++){
  V p=stitch[j],q=stitch[j+1];
  m.tube(p,mixv(p,q,.613f),.0014,M(CLOTH,0xcc8455),5);
 }
 V tilt=unit(Y+Z),normal=cross(X,tilt);
 for(int j=-5;j<=5;j++){
  if(abs(j)<2)continue;
  V a=contour(j*.168)-tilt*.088-Z*.004;
  m.tube(a+normal*.002,a+normal*.006,.0147,brass,16);
  m.tube(a+normal*.006,a+normal*.012,.0108,perla,16);
  m.tube(a+normal*.012,a+normal*.013,.0057,spine,6);
 }
 // University's gold mark on the center of the burgundy dash.
 V c=contour(0)-tilt*.088+normal*.011;
 m.obox(c,X*.256,normal*.012,tilt*.103,brass);
 m.obox(c+normal*.006,X*.248,normal*.008,tilt*.094,plum);
 lettering(m,"emblem",c+normal*.011,.144,.069,.004,inlay,X,tilt);
 for(int s:{1,-1}){
  V a=contour(s);
  for(int st=0;st<3;st++)m.obox(c+normal*.011+X*s*(.106f-.005f*st)+tilt*(.014f-.015f*st),X*(.021f+.007f*st),normal*.003f,tilt*.004f,inlay);
  // A continuous wraparound grip joins the dash to the two side cheeks.
  vector<V> arm;
  for(int k=0;k<=25;k++){
   float t=k/25.f;
   V p=a+V(.025f*s*powf(sinf(PI*t),2),.169f-.922f*t,-.037f-.204f*t+.051f*sinf(t*PI*1.6f));
   arm.push_back(p);
  }
  for(int k=0;k<25;k++){
   V p=arm[k],q=arm[k+1];
   m.quad(p,q,q-Z*.348,p-Z*.348,ruby);
   m.quad(p-X*s*.054,q-X*s*.054,q-X*s*.054-Z*.339,p-X*s*.054-Z*.339,rim);
   m.tube(p,q,.052,k>7?rim:red,24);
   if(k==0||k==5||k==6||k==7||k==14||k==15){
    m.tube(p,q,.054,brass,24);
    m.tube(p,mixv(p,q,.152f),.055,plum,24);
   }
   m.tube(p-X*s*.054-Z*.065,q-X*s*.054-Z*.065,.009,welt,8);
  }
  m.orb(arm[0],{.052,.051,.052},red,18,12);
 }
#include "footwell.hpp"
 m.instance(Transform(),V(1),5);
 b.add(m);
}
