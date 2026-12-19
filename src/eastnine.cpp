#include "architecture.hpp"
// East 9. Campus-axis projection of OSM way 1023544717. The concave east face is in the -Y direction.
// Calibrated to campus gallery off018 (vertical), 021 (drone oblique), 033 (front elevation).
Transform H({1230.5,727.6,0},86*deg);
constexpr float floorZ=2.26f,fl=4.22f,roofZ=floorZ+fl*6;
u32 coal=M(METAL,0x35444c),satin=M(STEEL,0xafbec3),wall=M(PANEL,0xf2f1e7),ice=M(PANEL,0xaabdc7),ice2=M(PANEL,0xd7e2e8),topcoat=M(PLASTER,0xe8edec),rf=M(TILES,0x958784),plinth=M(MARBLE,0xb7af9b),seam=M(PAINT,0x92999b),darkBlue=M(GLASSBLUE,0x385564),frame=M(PAINT,0x48555c);
#include "northentry.hpp"
void wing(Parts&out,float left,float right,float front,float rear,int which){
 float x=(left+right)*.5f,y=(front+rear)*.5f,w=right-left,len=rear-front;
 Trio t(out,H.at({x,y,13}),700,210);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 t.set(H);
 if(which==3)AEntrance::shell(t,x,y,w,len);
 else {
 b.block(x,y,-.13,w,len,roofZ+.13,which==0||which==3?wall:ice2);
 b.block(x,y,0,w+.57,len+.57,floorZ,plinth);
 }
 b.block(x,y,roofZ-.26,w+.52,len+.5,.49,topcoat);b.rect({x,y,roofZ+.25},X*w,Y*len,rf);
 for(float a:{-1.f,1.f}){
  b.block(x+a*(w*.5-.09),y,roofZ+.21,.29,len,.81,topcoat);
  b.block(x,y+a*(len*.5-.08),roofZ+.21,w,.24,.81,topcoat);
  m.block(x+a*(w*.5-.09),y,roofZ+1.02,.37,len,.067,wall);
  m.block(x,y+a*(len*.5-.08),roofZ+1.02,w,.37,.067,wall);
  for(float z=front+2;z<rear;z+=6.8f)m.block(x,z,roofZ+.24,w,.12,.08,topcoat);
  m.block(x+a*w*.25,y,roofZ+.24,.12,len,.08,topcoat);
 }
 b.block(x,rear-5.2,roofZ+.23,9.3,9.7,3.8,wall);
 b.block(x,rear-5.2,roofZ+4.,9.58,10,.27,topcoat);
 for(int i=1;i<4;i++)m.block(x-4.1+i*2.15,rear-10.08,roofZ+1.89,1.52,.11,1.7,darkBlue);
 for(float a:{-1.f,1.f}){
  if(which==3&&a>0)AEntrance::skylights(t,x,y,w,len);
  if(which==0)for(float yy=front+12;yy<rear-9;yy+=7){
   V p={x-3.5f,yy,roofZ+.65f};m.pole(p,.67,.47,frg);m.pole(p+Z*.67,.23,.69,frw);
  }
 }
 for(float sign:{-1.f,1.f}){
  Transform side({x+sign*w*.5f,y,0},sign*PI*.5f);
  t.set(H.then(side));
  if(which==3&&sign>0){AEntrance::north(t,len);t.reset();continue;}
  int N=lroundf((len-2.8)/4.3f);float width=(len-2.8)/N;
  b.block(0,-.076,floorZ-.32,len,.15,.44,ice2);
  for(int j=0;j<N;j++){
   float xx=-len*.5+1.4+(j+.5)*width;
   float yy=y+xx*sign;
   if(((sign>0&&which==0)||(sign<0&&which==3)||which==1||which==2)&& yy> -14 && yy<11)continue;
   bool core=j==N/2||j==N/2+1;
   if(core)m.block(xx,-.094,floorZ,width,.17,roofZ-floorZ,ice);
   for(int f=0;f<5;f++){
    float z=floorZ+f*4.447f;
    float ww=core?width*.61f:width*(j%3==0?.832f:.889f),h=core?3.11f:2.41f;
    float push=core?-.181f:0;
    pane(t,{xx,push,z+2.06f},ww,h,4,2,frame,0,.060,1);
    m.block(xx,push-.163f,z+1.922f-h*.5f,ww+.245f,.34,.145,ice2);
    if(!core&&j%3==1&&f>0){
     aircon(m,{xx+width*.414f,-.48f,z+2.31f},&d,1.12f);
     d.block(xx+width*.414f,-.28f,z+1.77f,1.31f,.68f,.135f,topcoat);
    }
    if(j==0||j%3==2)m.block(xx+width*.5f,-.125f,z,.19,.249f,fl,ice2);
   }
   if(j%3==1)d.pole({xx+width*.5f,-.189f,floorZ},roofZ-floorZ,.066f,satin,7);
  }
  t.reset();
 }
 for(int end:{-1,1}){
  t.set(H.then(Transform({x,end>0?rear:front,0},end>0?PI:0)));
  if(end>0||which==1||which==2){
   for(int h=0;h<6;h++)for(int j:{-1,1})pane(t,{j*4.6f,0,floorZ+fl*h+2.17f},5.28,2.52,5,2,coal);
   continue;
  }
  float center=which==3?1.18f:-1.6f;
  b.block(0,-.062,.07,w-3.8,.14,roofZ-.08,M(PLASTER,0xc7d3dc));
  for(int t:{1,-1})m.block(t*(w*.5f-.86),-.072,floorZ,1.759,.148,roofZ-floorZ-.175,M(PLASTER,0xe6e7e8));
  for(int k=0;k<6;k++)for(float s:{-.185f,.27f})m.block(0,-.149,floorZ+fl*k+s,w-.3f,.03,.029,seam);
  for(int j=-4;j<=4;j++)m.block(j*2.02,-.159,floorZ,.018,.02,roofZ-floorZ,seam);
  for(int j=0;j<6;j++){
   float z=floorZ+fl*j;
   pane(t,{center,-.174f,z+1.883f},4.413,3.786,5,3,frame,2,.07);
   if(j>0){
    b.block(center,-.241,z+.921,1.546,.103,2.374,M(GLASSGREY,0x19303b));
    m.block(center,-.302,z+.93,.047,.09,2.343,satin);
    m.block(center,-.311,z+3.277,4.38,.089,.068,satin);
   }
   if(j==0){
    for(int j0=0;j0<7;j0++){
     m.block(center,-3.18+j0*.353,2.154,4.968,.362,.152+(j0+1)*.153,plinth);
     m.block(center,-3.335+j0*.353,2.306+(j0+1)*.153,4.956,.057,.011,M(SLAB,0x847e71));
    }
    m.block(center,-.461,2.157,4.97,.923,1.224,plinth);
    for(float sign:{-1.f,1.f}){
     V p={center+sign*5.91f,-1.72f,2.231};
     m.orb(p+Z*.66f,{1.725,1.46,1.12},M(TURF,0x3c4f22),12,9);
     V q={center+sign*3.68f,-1.78f,2.219};
     m.pole(q,.631,.195,M(BARK,0x5d4024),8);
     for(int k=0;k<35;k++){
      V l=polar(k*2.394,1.085,.535+(k%4)*.16);
      V start=q+Z*.61;
      V mid=start+l*.64;
      V stop=start+l-Z*.753;
      V side=unit(l.xy()).perp()*.116;
      m.quad(start,mid-side,stop,mid+side,M(TURF,(k%2)?0x47662f:0x2b4e27));
     }
    }
    for(int side:{-1,1})d.block(center+side*1.879,-.19,z,.089,.19,3.46,coal);
    d.block(center,-.255,z+2.83,4.27,.125,.124,coal);
    continue;
   }
   m.block(center,-.69,z-.12,5.64,1.48,.29,topcoat);
   m.block(center,-1.47,z,5.67,.26,1.038,M(PLASTER,0xf7f8f5));
   d.block(center,-1.616,z+.925,5.671,.041,.054,M(PAINT,0xd6d7d8));
   d.block(center,-1.614,z-.008,5.666,.038,.058,M(PAINT,0xaba9a2));
   for(int side:{-1,1})m.block(center+side*2.768f,-.75,z,.17,1.52,.928,wall);
   handrail(d,{center-2.83f,-1.386f,z+1.016f},{center+2.83f,-1.386f,z+1.016f},.817f,1.169f,satin,3);
   for(int side:{-1,1})handrail(d,{center+side*2.83f,-1.38f,z+1.016f},{center+side*2.83f,-.17f,z+1.016f},.813f,1.21f,satin,3);
  }
  lettering(m,which==3?"E9A":"D",{which==3?6.54f:5.93f,-.216f,roofZ-6.69f},1.637,1.628,.124,M(GOLD,0xf6c059),X,Z,M(PAINT,0xa77837));
  if(which==3){
   // Continuation of the level avenue forecourt and its slight planted return.
   b.block(3.46,-7.47,.009,10.11,14.975,2.219,M(92,0xc1b7a9));
   b.block(7.678,-8.551,.012,6.15,17.136,2.229,M(GRASS,0x637b43));
   b.quad({10.748,-17.10,2.242},{15.1,-18.82,-.05},{15.07,1.48,-.05},{10.748,.12,2.242},M(GRASS,0x667d46));
   b.quad({4.603,-17.08,2.242},{6.73,-21.88,-.042},{14.94,-21.43,-.042},{10.72,-17.14,2.242},M(GRASS,0x718847));
   m.block(4.632,-8.063,2.189,.131,15.993,.135,plinth);
   // Low white hoops and blue directional signs by the steps. Venue lettering too small to verify.
   for(int k=0;k<19;k++){
    V p={4.965f+k*.372f,-15.98f,2.224f};
    d.pole(p,.497,.016,frw,6);
    d.pole(p+X*.32,.497,.016,frw,6);
    d.ring(p+Z*.487+X*.16,X,Z,.16,.016,frw,10,5,0,PI);
    m.box(p+Z*.12+X*.181,{.376,.038,.038},frw);
   }
   V s={4.51,-12.331,2.205};
   m.pole(s,3.016,.064,frg,8);
   m.box(s+Z*2.914,{1.197,.161,.988},frw);
   m.box(s+Z*2.913-Y*.067,{1.157,.089,.938},M(PAINT,0x255488));
   V x=s+Z*2.945-Y*.118;
   d.beam(x-Z*.262,x+Z*.218,.104,.023,frw,Y);
   for(int k:{-1,1})d.beam(x+Z*.217,x+X*.204*k,.094,.022,frw,Y);
   V blue={4.41,-15.771,2.225};
   m.box(blue+Z*.822,{.738,.222,1.589},frw);
   m.box(blue+Z*.822-Y*.09,{.666,.085,1.528},M(PAINT,0x254e87));
   d.ring(blue+Z*1.073-Y*.141,X,Z,.21,.022,frw,20,5);
   d.beam(blue+Z*.89-Y*.143,blue+Z*1.244-Y*.143,.056,.012,frw,Y);
   for(int i=0;i<5;i++)lettering(m,"yf"+to_string(i),{-6.47f,-.206f,roofZ-6.126f-i*2.224f},1.51f,1.698f,.151f,M(GOLD,0xf6c059),X,Z,M(PAINT,0xa77331));
  }
 }
 t.reset();
}
float arcY(float x){return -.00405f*(x-6)*(x-6);}
void link(Parts&out){
 Trio t(out,H.at({3,0,14}),1075,270);t.set(H);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 constexpr int N=96;float l=-52,r=63,high=roofZ-2.09f,base=floorZ+7.61f;
 for(int i=0;i<N;i++){
  float x=l+(r-l)*i/N,u=l+(r-l)*(i+1)/N;
  V a={x,arcY(x)},c={u,arcY(u)},ax=unit(c-a),in=ax.perp();
  V A={x,10.96f},B={u,10.96f};
  b.quad(a+Z*high,c+Z*high,B+Z*high,A+Z*high,rf);
  b.quad(a+Z*base,A+Z*base,B+Z*base,c+Z*base,ice2);
  b.quad(B+Z*base,A+Z*base,A+Z*high,B+Z*high,wall);
  b.beam(a+Z*(high+.26f),c+Z*(high+.26f),.37,.7,wall);
  b.beam(A+Z*(high+.27f),B+Z*(high+.27f),.29,.71,wall);
  if(i%5==1)m.beam(a+Z*(high+.05f),A+Z*(high+.05f),.1,.078,topcoat);
  for(float j:{.23f,.58f})m.beam(mixv(a,A,j)+Z*(high+.05f),mixv(c,B,j)+Z*(high+.05f),.096,.076,topcoat);
  for(int j=0;j<3;j++){
   float h=(high-base)/3,z=base+j*h;
   b.quad(a+Z*z,c+Z*z,c+Z*(z+h),a+Z*(z+h),shade(M(GLASSBLUE,0x668891),rr(.95,1.05)));
   b.beam(a-in*.075+Z*(z+.77),c-in*.075+Z*(z+.77),.28,1.54,ice2);
   b.beam(a-in*.072+Z*(z+h-.25),c-in*.072+Z*(z+h-.25),.26,.51,ice2);
   m.beam(a-in*.1+Z*(z+.754f),c-in*.1+Z*(z+.754f),.289,.046,seam);
   for(float v:{z+1.554f,z+1.98f,z+h-.911f,z+h-.492f}){
    m.beam(a-in*.057+Z*v,c-in*.057+Z*v,.124,.056,frg);
    if(i>0&&i<N-1&&rn()<.009f)d.block(x,a.y-.22,v,.32,.4,.09,satin);
   }
   m.box(a-in*.085+Z*(z+h*.5f),{.063f,.185f,h+.01f},satin);
   if(i%2==0){
    m.tube(a-in*.221+Z*(z+.074),a-in*.221+Z*(z+h-.02f),.033f,satin,6);
    m.beam(A+Z*(z+2.42f),V(u*2-x,10.96f,z+2.42f),.07,2.55,glass());
   }
   for(float k:{.12f,.29f,.435f})d.tube(a-in*.425+Z*(z+k),c-in*.425+Z*(z+k),.022,satin,6);
   d.tube(a-in*.424+Z*z,a-in*.424+Z*(z+.53f),.018,satin,6);
   d.tube(a-in*.424+Z*z,a+Z*z,.024,satin,6);
  }
  if(i%7==1){
   for(auto pt:{a+in*1.41f,A-Y*1.37f}){
    b.pole(pt,base+.05,.46f,wall,14);
    m.pole(pt+Z*floorZ,.634,.55,plinth,14);
    for(float elev:{.64f,2.29f,3.951f,5.654f})d.pole(pt+Z*(floorZ+elev),.039,.467,frg,17);
    m.pole(pt+Z*(base-.39),.37,.58,topcoat,14);
   }
   b.beam(a+Z*(base-.18),A+Z*(base-.18),.41,.4,ice2);
   d.tube(a+in*.38+Z*(base-.53),a+in*.38+Z*(base-.12),.064,frg);
  }
 }
 // Curved band over the walk-through colonnade. Seen from the lake C is on
 // the left, B on the right. Both letters are aligned with their respective wings.
 for(float x:{-14.88f,28.745f}){
  V ax=unit(V(1,-.00810f*(x-6))),normal=cross(ax,Z);
  V p=V(x,arcY(x),base+.797f)+normal*.323f;
  lettering(b,x<0?"BC":"BB",p,x<0?1.095:1.052,1.16,.093,M(GOLD,0xfac667),ax,Z,M(PAINT,0x9a7136));
 }
 for(int i=0;i<N;i++){
  float x=l+(r-l)*i/N,u=l+(r-l)*(i+1)/N;
  V a(x,arcY(x)),c(u,arcY(u)),in=unit(c-a).perp();
  m.beam(a-in*.182+Z*(base-.048),c-in*.182+Z*(base-.048),.263,.125,topcoat);
  d.box(a-in*.219+Z*(base+.76),{.014,.017,1.495},M(PAINT,0xb0b3b4));
  if(i%4==2){
   for(float y:{1.9f,5.75f,8.29f})m.box(a+in*y+Z*(base-.062),{.284,1.229,.136},M(PANEL,0xd6d8d6));
  }
 }
 for(float x:{-36.f,-13.f,24.f,47.f}){
  b.block(x,4.91,floorZ,14.,8.81,base-floorZ,ice);
  for(int k:{-1,1}){
   m.block(x+k*6.23f,.381f,floorZ,1.141,.431,base-floorZ,ice2);
   for(int h=0;h<6;h++)d.block(x+k*6.23f,.148f,floorZ+1.23*h,1.147,.052,.018,seam);
  }
  b.block(x,.107,floorZ+3.878,11.68,1.72,.207,topcoat);
  d.block(x,-.76,floorZ+3.971,11.76,.051,.056,satin);
  for(int k:{-1,1})m.block(x+k*2.627,.18f,floorZ,.253,.496,3.826,satin);
  for(int j=-4;j<=4;j++){
   pane(t,{x+j*1.462f,.435f,floorZ+2.1f},1.381f,4.1f,1,2,frame,2);
   pane(t,{x+j*1.462f,.435f,floorZ+5.73f},1.381f,2.785f,1,2,frame);
  }
 }
 t.reset();
}
struct Segment{V coast,foot,post,road,back;};
void shore(Parts&out){
 ifstream f("shore.txt");int n;f>>n;vector<Segment> s(n);
 for(auto&p:s){
  for(V*q:{&p.coast,&p.foot,&p.post,&p.road,&p.back})f>>q->x>>q->y;
  p.post.z=.169;p.foot.z=.166;p.road.z=floorZ-.086;p.back.z=floorZ-.086;
 }
 Trio t(out,H.at({3,-61,2}),720,228);auto&b=t.b;auto&m=t.m;auto&d=t.d;t.set(H);
 u32 stone=M(PLASTER,0xe7e6d9),tiles=M(92,0xb7af9f),grass=M(TURF,0x829039),road=M(ASPH,0x6c6b68);
 for(int i=1;i<n;i++){
  auto a=s[i-1],c=s[i];
  V x=a.post,y=c.post,ax=unit(y-x),normal=ax.perp();
  b.quad(a.coast-Z*.6,c.coast-Z*.6,c.coast+Z*.186,a.coast+Z*.186,M(WALL,0x5b625b));
  b.quad(a.coast+Z*.164,c.coast+Z*.164,c.foot,a.foot,tiles);
  b.beam(x+Z*.11,y+Z*.11,.32,.235,stone);
  b.beam(x+Z*.39,y+Z*.39,.15,.37,stone);
  b.beam(x+Z*.79,y+Z*.79,.213,.14,stone);
  m.beam(x+Z*.54,y+Z*.54,.167,.062,shade(stone,.83));
  d.beam(x+Z*.47-normal*.089,y+Z*.47-normal*.089,.015,.022,shade(stone,.73));
  d.beam(x+Z*.288-normal*.089,y+Z*.288-normal*.089,.015,.022,shade(stone,.73));
  b.obox(x+Z*.555,ax*.239,normal*.255,Z*1.126,stone);
  for(float g:{.32f,.68f}){
   V p=mixv(x,y,g)+Z*.576;
   m.pole(p,.178,.128,stone,7);
   d.frustum(p+Z*.114,p+Z*.179,.082,.182,stone,8);
  }
  d.obox(x+Z*1.12,ax*.251,normal*.267,Z*.095,stone);d.orb(x+Z*1.177,V(.074),stone,8,4);
  b.quad(a.foot,c.foot,c.road,a.road,grass);
  b.quad(a.road,c.road,c.back,a.back,road);
  m.beam(a.road+Z*.04,c.road+Z*.04,.25,.13,M(CONCRETE,0xb3af9f));
  m.beam(a.back+Z*.04,c.back+Z*.04,.25,.13,M(CONCRETE,0xb3af9f));
  V P=a.back.height(floorZ-.047),Q=c.back.height(floorZ-.047);
  b.quad(a.back,c.back,Q,P,plinth);
  b.quad(P,Q,Q.height(floorZ-.047)-Y*Q.y,P.height(floorZ-.047)-Y*P.y,tiles);
  if(i==13||i==31||i==49||i==66){
   for(int step=0;step<14;step++){
    V p=mixv(a.foot,a.road,step/14.f);
    V q=mixv(c.foot,c.road,step/14.f);
    V k=mixv(a.foot,a.road,(step+1)/14.f);
    V l=mixv(c.foot,c.road,(step+1)/14.f);
    b.quad(p,q,q.height(l.z+.022),p.height(k.z+.022),ice);
    b.quad(p.height(k.z+.022),q.height(l.z+.022),l+Z*.022,k+Z*.022,plinth);
    d.beam(p.height(k.z+.024),q.height(l.z+.024),.058,.017,stone);
   }
  }
  for(int j=0;j<12;j++){
   V p=mixv(a.foot,a.road,j/12.f),q=mixv(c.foot,c.road,j/12.f);
   if(i==13||i==31||i==49||i==66)continue;
   for(int k=0;k<15;k++){
    V p0=mixv(p,q,rn())+unit(a.road-a.foot)*rr(0,1.31);
    V u=polar(rr(0,tau),.021);
    d.quad(p0-u,p0+u,p0+u*.36+Z*.059,p0-u*.36+Z*.059,shade(M(PLASTER,0x809329),rr(.44,1.35)));
   }
  }
 }
 for(int j:{0,n-1}){
  auto k=s[j];V u=k.back,v=u-Y*k.back.y;
  for(V q:{k.foot,k.road,u}){V w=q.x==u.x?v:q.x==k.foot.x?k.road:u;
   if(q.x==k.road.x)continue;
   V step=j==0?unit(V(-.817,.581)):unit(V(.827,-.559));
   bool garden=q.x==k.foot.x;
   float span=garden?17.31f:12.81f;
   V c=step*span;
   V s=(q+c).height(-.054),t=(w+c).height(-.054);
   if(!garden)t=w.height(-.036)+step*1.677;
   b.quad(q,w,t,s,garden?grass:M(92,0xbeb3a5));}
 }
 ifstream rows("axis9.dat");
 for(int j=0;j<6;j++){
  V center,u,v;float w,h;
  for(V* p:{&center,&u,&v})rows>>p->x>>p->y>>p->z;
  rows>>w>>h;if(!rows)abort();
  V a=unit(cross(u,v));
  string id="lawn"+to_string(j);
  lettering(b,id,center+Z*.049f,w,h,.835,M(TURF,0x985037),u,v,M(TURF,0x633825));
  for(auto &g:letters.at(id)){
   for(int k=0;k<g.idx.size();k+=3){
    auto pt=[&](int i){V t=g.pts[g.idx[k+i]];return center+u*(w*t.x)+v*(h*t.y)+a*.89f;};
    V x=pt(0),y=pt(1),z=pt(2);
    int count=int(len(cross(y-x,z-x))*10);
    for(int q=0;q<count;q++){
     float b1=rn(),b2=rn();if(b1+b2>1)b1=1-b1,b2=1-b2;
     V q1=x+(y-x)*b1+(z-x)*b2+a*rr(-.016,.061);
     d.rect(q1,unit(u+a*rr(-1,1))*.176,unit(v+a*rr(-1,1))*.184,shade(M(TURF,0xae623b),rr(.81,1.29)));
    }
   }
  }
 }
 t.reset();
}
#include "courtfixture.hpp"
void court(Parts&out){
 Trio t(out,H.at({0,-21,3}),680,275);auto&b=t.b;auto&m=t.m;auto&d=t.d;t.set(H);
 u32 stone=M(BRICKPAVE,0xa7a39a),grass=M(TURF,0x739041),basalt=M(91,0x605749),glass1=M(GLASSGREY,0x3c4745);
 b.block(2.661,17.1,-.28,152.322,48.5,floorZ+.28,stone); // don't intrude through the recessed north doors
 b.block(3,-22,0,94,44,floorZ,stone);
 b.block(1,56,-.1,150,33,floorZ-.18,grass);
 for(int i=-4;i<=4;i++)m.rect({3+4.32f*i,-20,floorZ+.012f},X*.083,Y*39,M(92,0x918a7f));
 for(int j=1;j<=6;j++)m.rect({3,-6.f*j,floorZ+.013f},X*37,Y*.091,M(92,0x938e82));
 for(int side:{-1,1}){
  float x=5+side*32;
  V p={x,-26,floorZ};
  b.box(p,{17.3,30,.19},grass);
  b.box(p+Y*65.6f-Z*.069f,{12.2,38,.22},grass);
  for(int k:{-1,1}){
   b.box(p+X*(8.61*k),{.317,30,.34},plinth);
   b.box(p+Y*(14.98*k),{17,.31,.34},plinth);
   for(int j=0;j<12;j++){
    m.orb(p+V(k*7.7f,-13+j*2.35f,.48),{.83,.87,.685},M(TURF,choose({0x536526,0x6a7324,0x637437})),10,7);
   }
  }
  b.orb(p+Z*.055f,{4.3,11.9,.684},M(TURF,0x591e31),18,8);
  for(int k=-1;k<=1;k++){
   V a=p+Y*(k*7.26f);m.orb(a+Z*.83f,{2.22,2.1,1.08},M(TURF,0x547331),17,8);
  }
 }
 for(int i=0;i<11;i++)b.block(4,-3.9+i*.48,floorZ,42.,.51,(i+1)*.063,plinth);
 for(int j:{-1,1}){
  for(int i=0;i<9;i++){
   V a(4+j*(6.11+1.455*i),-23.35,floorZ+.038);
   m.rect(a,X*.069,Y*34.25,M(PAINT,i?0xe0b546:0x287489));
  }
  for(int i=0;i<5;i++)m.rect({4+j*11.941,-39.41+i*8.301,floorZ+.041},X*11.86,Y*.074,M(PAINT,0x356f92));
 }
 squareMonument(t,{4,-26.88f,floorZ});
 for(int i:{-1,1})for(int j=0;j<7;j++){
  V a={5+i*(22.f+j*.63f),-13-j*4.f,floorZ};
  m.pole(a,.161,.7,plinth);m.pole(a+Z*.162,.015,.55,M(MUD,0x574732));
 }
 t.reset();
}
int main(){
 Pack file("eastnine");Parts out(file);
 wing(out,-74.18,-51.61,-41.41,84.31,0);
 wing(out,-24.25,-5.51,10.73,77.66,1);
 wing(out,18.55,38.94,10.8,70.11,2);
 wing(out,63.03,83.8,-64.29,59.94,3);
 link(out);shore(out);court(out);
}
