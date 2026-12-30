#include "architecture.hpp"
u32 truss=M(PAINT,0xb93b49), brick=M(BRICK,0xb35544), grit=M(92,0x998d7d), gravel=M(CONCRETE,0x877d6a), edge=M(EVEN,0x8c5540), roof=M(ROOF,0x615f5d);
void channel(Trio&t,V a,V b,float width,float depth, V facing=Y){
 V vec=unit(b-a),x=unit(cross(vec,facing)),y=unit(cross(vec,x));auto&m=t.m;auto&d=t.d;
 float l=len(b-a);
 for(int i:{-1,1}){
  for(int j:{-1,1}){
   V p=(x*((width-.075f)*i)+y*((depth-.075f)*j))*.5f;
   m.beam(a+p,b+p,.081,.081,truss,y);
   d.beam(a+p+x*(.042*i),b+p+x*(.042*i),.012,.09,shade(truss,1.18),y);
  }
  int n=max(1,int(l/.886f+.5f));
  for(int j=0;j<=n;j++){
   V p=mixv(a,b,float(j)/n);
   m.obox(p+x*(.5f*i*(width-.072f)),vec*.131,y*depth,x*.076,truss);
   m.obox(p+y*(.5f*i*(depth-.072f)),vec*.156,x*width,y*.087,truss);
   if(facing.y>.5)for(float c:{-.5f,.5f}){
    V u=p+x*(c*(width-.077f))+y*(.5*i*(depth+.02));
    d.tube(u,u+y*(.03*i),.022f,frg,6,2);
   }
  }
 }
}
void axialRoof(Trio&t,float halfX,float halfY,float h,float rise){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 V left(-halfX-.62,0,h+rise),right(halfX+.62,0,h+rise);
 b.tube(left,right,.127,roof,12);
 for(int sign:{-1,1}){
  V fall(0,(halfY+.93)*sign,-rise);
  b.quad(left,right,right+fall,left+fall,roof);
  m.beam(left+fall-Z*.137,right+fall-Z*.137,.286,.237,shade(roof,.66f));
  m.beam(left+fall-Z*.22,right+fall-Z*.22,.241,.28,M(WOOD,0x543b30));
  m.quad(left-Z*.243,right-Z*.243,right+fall-Z*.245,left+fall-Z*.245,shade(roof,.77));
  for(int s:{-1,1}){
   V tip(s*halfX,0,h);
   m.tri(tip+Y*(halfY*sign),tip+Z*rise,tip,brick);
   m.beam(tip+Z*rise+X*.56*s,tip+Z*rise+fall+X*.56*s,.19,.233,roof);
  }
  for(float x=-halfX;x<halfX;x+=.48){
   d.beam({x,(halfY-.19)*sign,h-.51f},V(x,0,h+rise-.265)+fall,.113,.153,M(WOOD,0x443734));
   d.tube({x,(halfY-.55)*sign,h+.162},V(x,0,h+rise+.036)+fall,.052,roof,6);
  }
 }
}
void hallSign(Mesh&m){
 // Neutral monogram and brass lettering
 for(float x:{-.709f,.68f}){
  float w=x<0?1.05f:.878f;int count=x<0?5:6;
  m.block(x,-2.508,1.147,.083,.084,8.083,truss);
  m.block(x,-2.504,0,.139,.157,1.441,frb);
  for(int j=0;j<count;j++){
   V c(x,-2.822,8.58f-(j+.50f)*5.577f/count);
   m.box(c,{w,.081,w},M(PAINT,0xc1ae8b));
   m.box(c-Y*.036f,{w-.068,.06,w-.066},M(PAINT,0x455968));
   lettering(m,(x<0?"hist":"uni")+to_string(j),c-Y*.087,w*.84,w*.847,.059,M(PAINT,0xf5d695));
   m.box(c+Y*.236,{.064,.48,.057},frb);
  }
 }
 for(float h:{2.973f,8.554f,10.266f})m.box({0,-2.417,h},{4.728f,.073,.06},h>9?truss:frg);
 m.tube({0,-2.623,10.14},{0,-2.823,10.14},1.283,M(PAINT,0x133c70),39,0);
 // Open edition uses a simple H in place of the university's emblem.
 m.tube({0,-2.816,10.14},{0,-2.844,10.14},1.236,M(PAINT,0xf5eddb),48);
 lettering(m,"emblem",{0,-2.845,10.14},1.35,1.31,.025,M(PAINT,0x133c70));
}
void mainHall(Parts&out){
 // Main courtyard is on the north side. Local +X therefore points west.
 V pt(-27.73,391.59);
 Trio t(out,pt);Transform g(pt,PI);t.set(g);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 float eave=7.39;
 b.block(0,8.47,-.2,125.58,16.94,7.622,brick,31,.739);
 b.block(0,8.47,-.07,125.74,17.08,.54,M(EVEN,0x683e2b));
 for(int side:{0,1}){
  t.set(g.then(Transform(V(0,side?16.94f:0.f,0),side?PI:0)));
  for(int s:{1,-1})for(int j=0;j<16;j++){
   float x=(14.82f+j*3.04f)*s;
   if(j%5==4){
    m.pole({x,-.119,.161},eave-.31,.064,M(PAINT,0x7d503e),8);
    m.curve({{x,-.119,eave-.6f},{x,-.121,eave-.391f},{x,-.77,eave-.172f}},.074,frb);
   }
   for(float a:{-.652f,.652f}){
    pane(t,{x+a,0,2.59},.926,3.78,2,3,frw,1,.047f);
    pane(t,{x+a,0,5.568},.936,.872,1,1,frg,2,.051f);
    m.block(x+a,-.069,.614,1.06,.218,.085,edge);
   }
  }
  for(int j=-3;j<=3;j++){
   float x=j*3.73;
   pane(t,{x,0,2.411},j==0?4.013:2.99,4.189,3,4,frb,1,.069);
   pane(t,{x,0,5.615},j==0?4.012:3.01,.704,3,1,frg,1,.055);
   m.block(x,-.174,.217,3.13,.212,.058,edge);
  }
  if(side)for(float x:{-29.4f,29.4f}){
    pane(t,{x,-.242f,2.31},3.05,4.25,3,4,frb,2);
    for(float k:{-1.f,1.f})m.beam({x,-2,7.951f},{x+1.986f*k,-2,6.32f},.67,.24,truss);
  }
 }
 t.set(g.then(Transform(V(0,8.47,0))));axialRoof(t,62.8f,8.47f,eave,1.48);
 t.set(g);
 for(int a:{-1,1}){
  for(int j=0;j<4;j++){
   float x=a*(2.44f+3.218f*j);
   float h=j==0?10.711f:9.653f-.534f*(j-1);
   float wid=j==0?.751f:.625f;
   V f(x,-2.43,h),r(x,18.37,h);
   channel(t,f.height(.16f),f,wid,.73);
   channel(t,r.height(.16f),r,wid,.73);
   // Three pitched lattice beams on either side of the central gable.
   // The short return at the inner end comes before the long roof chord.
   if(!j)channel(t,f,r,wid,.731f,Z);
   else{
    V inset=X*(-a*2.937)+Z*.539;
    channel(t,f+inset,r+inset,wid,.61,Z);
    for(V tip:{f,r}){
     V q=tip+inset;
     channel(t,tip,q,.67,.777);
     for(int k=0;k<=8;k++){
      V v=mixv(tip,q,float(k)/8);
      for(int s:{1,-1})m.block(v.x,v.y+s*.376,v.z-.267,.067,.058,.572,shade(truss,1.128));
     }
    }
   }
   for(V q:{f,r}){
    b.block(x,q.y,.023,wid+.286,.952,.261,M(91,0x64302a));
    d.block(x,q.y,.28,wid+.038,.832,.06,shade(truss,.73));
    if(j==0)channel(t,q,{0,q.y,h+2.442f},.768,.73);
   }
  }
 }
 channel(t,{0,-2.43,13.13},{0,18.37,13.13},.71,.524,Z);
 for(float y=-.053f;y<18.1f;y+=1.743){
  for(float s:{-1.f,1.f}){
   m.beam({0,y,12.943},{s*2.417f,y,10.517f},.188,.152,truss);
   m.beam({0,y,13.17},{s*2.417f,y,10.734f},.176,.211,truss);
   m.beam({0,y+.11f,13.18},{s*2.445f,y+.11f,10.728f},.064,.268,truss);
  }
 }
 // Each sign faces outwards. The south truss is at y=18.37, the north at -2.43.
 hallSign(m);
 m.set(g.then(Transform(V(0,18.37f-2.43f,0),PI)));
 hallSign(m);
 t.reset();
}
void yard(Parts&out){
 V base(-27.61,395.65,0);
 Trio t(out,base);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 Transform g(base);
 t.set(g);
 b.rect({0,14.46,.037},X*51,Y*35,M(GRASS,0x707e3c));
 for(int s:{-1,1}){
  b.rect({s*11.192f,16,.072},X*2.886,Y*20.32,M(BRICKPAVE,0x998575));
  b.rect({s*19.4f,14.49f,.053},X*2.22,Y*31.47,grit);
  b.rect({0,16+8.78*s,.089},X*19.5f,Y*2.802,M(BRICKPAVE,0x998575));
  // 6b05cd9a, 36-38 seconds. Red brick knee wall with slim grey coping.
  u32 bedbrick=M(BRICK,0xa85d46),bedcap=M(SLAB,0xa29a8a);
  m.box({s*9.63f,16,.241},{.321,15.334,.334},bedbrick);
  m.box({s*9.63f,16,.421},{.354,15.389,.049},bedcap);
  for(float side:{-1.f,1.f})d.box({s*9.63f+side*.11f,16,.451},{.075,15.322,.037},M(PAINT,0x77533b));
  m.box({0,16+7.51*s,.241},{19.343,.334,.334},bedbrick);
  m.box({0,16+7.51*s,.421},{19.321,.358,.052},bedcap);
  d.box({0,16+7.51*s,.456},{19.27,.185,.026},M(PAINT,0x835e43));
  for(int j=0;j<51;j++)d.box({j*.385f-9.622f,16+7.51*s,.465},{.017,.258,.012},bedcap);
  if(s<0)b.rect({0,16,.319},X*19.249,Y*15.032,M(GRASS,0x8f883e));
  for(int j=0;j<3;j++){
   float x=s*(4.916+j*4.32);
   m.pole({x,1.1,0},1.43,.185,M(BARK,0x644f37),8);
   V f=base+V(x,1.1,1.6);
   hedge(out,f,{2.75,2.61,2.55},0x355127,0,.91f);
  }
  for(float x:{-6.7f,6.7f})m.box({x,16+6.1f*s,.141},{.44,.35,.241},M(PAINT,0x31393a));
 }
 b.rect({0,36.65,.061},X*21.16f,Y*22.77,grit);
 b.rect({-1,28.84,.046},X*137,Y*8.79,grit);
 b.rect({.4,53.437,.055},X*138,Y*7.565,grit);
 for(int j=-3;j<=3;j++){
  if(j==0)continue;
  m.rect({j*2.16,34.51,.083},X*.281,Y*13.377,edge);
 }
 t.reset();
}
void side(Parts&out,V center,float wd,float dep,float angle){
 Trio t(out,center);Transform g(center,angle);
 t.set(g);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 b.block(0,0,-.12,wd,dep,6.316,brick,31,.74);
 b.block(0,0,.022,wd+.162,dep+.166,.446,edge);
 b.block(0,0,6.08,wd+.517,dep+.48,.339,M(EVEN,0x877c6e));
 b.block(0,0,6.387,wd-.108,dep-.108,.113,M(CONCRETE,0x645f58));
 for(int j=0;j<4;j++){
  float span=j%2?dep:wd;float depth=j%2?wd:dep;
  float a=PI*.5f*j; t.set(g.then(Transform(polar(a-PI*.5f,depth*.5f),a)));
  m.block(0,.09,6.39,span+.38,.36,.329,grit);
  int n=int(span/3.33);float w=(span-1.83f)/n;
  for(int i=0;i<n;i++){
   float x=(i-(n-1)*.5f)*w;
   if(i==n/2&&j%2==0){
    pane(t,{x,0,2.16},2.56,3.91,3,3,frb,2,.052);
    m.box({x,-.743,4.566},{3.82,1.812,.26},grit);
   }else{
    pane(t,{x,0,2.857},w*.75,4.09,3,4,frg,0,.052);
    if(i%2==1)aircon(m,{x+.16f,-.241,5.511f},&d,.92);
   }
  }
 }
 t.set(g);
 for(float x=-wd*.5f+1.2;x<wd*.5f-.11;x+=3.25)d.box({x,0,6.52},{.05,dep-.37,.04},grit);
 for(float y=-dep*.5f+1.2;y<dep*.5f-.11;y+=2.52)d.box({0,y,6.54},{wd-.34,.067,.079},grit);
 for(float s:{1.f,-1.f})for(float i=-wd*.5f+7;i<wd*.5f-3.5;i+=11.76){
  V a(i,s*dep*.321,6.5);
  m.box(a+Z*.48,{1.573,1.26,.969},frw);
  m.pole(a+Z*.947,.081,.473,frb,14);
  for(int j=-4;j<=4;j++)d.box(a+V(0,j*.095,1.03),{.729,.035,.033},frg);
  d.curve({a+X*.31,a+X*.83,a+X*1.075-Z*.41,a+X*1.08-Y*2.77},.09,frg,6);
 }
 t.reset();
}
int main(){
 Pack p("history");Parts out(p);
 mainHall(out);
 side(out,{-70.72,405.52},39.87,27.46,PI);
 side(out,{18.75,408.818},30.83,13.17,PI);
 side(out,{9.72,437.98},52.42,14.016,PI);
 side(out,{-63.02,437.97},50.22,14.128,PI);
 yard(out);
}
