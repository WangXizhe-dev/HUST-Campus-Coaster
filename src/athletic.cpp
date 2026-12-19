#include "park.hpp"
u32 line=M(PAINT,0xf4f3e2),tennis=M(ASPHRED,0x3a857d),azure=M(ASPHRED,0x3167a3),redT=M(ASPHRED,0xc45642),carpet=M(TURF,0x386637),edge=M(METAL,0xbdbdb8);
void flat(Mesh&m,V a,V q,float w,u32 color){
 V x=unit((q-a).xy()).perp()*w*.5f;
 m.quad(a-x,q-x,q+x,a+x,color);
}
void arc(Mesh&m,V c,float r,float w,u32 col,float start=0,float A=tau,int n=60){
 for(int i=0;i<n;i++){
  float a=start+A*i/n,b=a+A/n;
  m.quad(c+polar(a,r-w*.5),c+polar(a,r+w*.5),c+polar(b,r+w*.5),c+polar(b,r-w*.5),col);
 }
}
void net(Trio&t,V p,float w,float h,float depth,int s){
 auto&m=t.m;auto&d=t.d;
 u32 cord=M(CLOTH,0xc5cdc6);
 V g=Y*(depth*s);
 for(int side:{-1,1}){
  V a=p+side*X*w*.5;
  m.pole(a,h,.062,line,8);
  m.tube(a+g,a+Z*h+g*.66,.042,line,7);
  m.tube(a+Z*h+g*.66,a+Z*h,.036,line,7);
  m.tube(a,a+g,.036,line,7);
  for(int j=1;j<12;j++)d.tube(a+g*j/12.f,a+Z*h+g*(.66*j/12.f),.0067,cord,3);
 }
 m.tube(p-X*w*.5+Z*h,p+X*w*.5+Z*h,.07,line,9);
 for(int k=0;k<44;k++){
  V a=p+X*(w*(k/44.f-.5f));
  d.tube(a+g,a+g*.66+Z*h,.007,cord,3);
  d.tube(a+Z*h,a+Z*h+g*.66,.006,cord,3);
 }
 for(int j=1;j<=16;j++){
  V a=p+Z*(h*j/16.f),v=a+g*(1-.34*j/16.f);
  d.tube(v-X*w*.5,v+X*w*.5,.0067,cord,3);
  for(int side:{-1,1})d.tube(a+X*w*.5*side,v+X*w*.5*side,.007,cord,3);
 }
}
void lamps(Trio&t,V p,float h,float side){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 b.frustum(p,p+Z*h,.251,.107,frw,11);
 m.pole(p,.816,.356,M(PAINT,0x78838b),10);
 V top=p+Z*h;
 float facing=side;
 for(int k=0;k<3;k++){
  V a=top-Z*(k*.752f);
  m.beam(a-Y*2,a+Y*2,.141,.146,frg);
  for(int j=-2;j<=2;j++){
   V q=a+Y*(j*.708)+X*.195*facing;
   m.box(q,{.341,.579,.634},frg);
   V v=unit(V(facing,0,-.731));
   V u=cross(Y,v);
   m.rect(q+v*.314,Y*.568,u*.584,M(PAINT,0xd2d4cb));
   d.ring(q+v*.332,Y,u,.248,.022,frb,14,5);
  }
 }
}
// 400 m oval. 36.5 m inside radius and 84.39 m parallel straights
void oval(Parts&out,Transform loc,bool west){
 Trio t(out,loc.p,633,135);t.set(loc);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 mat=M(ASPHRED,west?0xbd624c:0xc26454),base=M(ASPHRED,west?0x638680:0x2e5489);
 float z0=.125;bool east=loc.p.x>1500; if(east)base=mat;
 b.rect(Z*.048,X*(west?99.466:east?95.18:103.572),Y*(east?182.96:190.421),base);
 float r=36.51,w=9.757,half=42.195;
 for(int side:{1,-1}){
  b.rect({side*(r+w*.5),0,.079},X*w,Y*(2*half+.018),mat);
  V origin(0,half*side,.079);
  float st=side==1?0.f:PI;
  arc(b,origin,r+.5*w,w,mat,st,PI,96);
  for(int j=0;j<=8;j++){
   float radius=r+1.219*j;
   arc(m,origin+Z*.013,radius,.056,line,st,PI,96);
   m.rect({radius*side,0,.094},X*.057,Y*84.42,line);
   if(j<8){
    V a(side*(radius+.61),-side*half,.098);
    m.rect(a,X*1.22,Y*.088,line);
    for(int k=0;k<11;k++)m.rect(a+Y*6.663*k*side+X*.368,Z*0+X*.27,Y*.113,M(PAINT,k%2?0xe5b447:0xcbe3ca));
    float angle=st+float(j)*.207;
    flat(m,origin+polar(angle,radius,.023),origin+polar(angle,radius+1.186,.023),.082,line);
   }
  }
 }
 // Long jump runway; blue apron and painted throwing sectors
 if(!west){
  b.rect({-51.26,0,.078},X*5.941,Y*135.1,mat);
  for(int j:{-1,0,1})m.rect({-51.26+j*1.77,0,.095},X*.059,Y*130.94,line);
  for(int j:{-1,1})b.rect({-51.29,j*66.8,.099},X*5.906,Y*8.603,M(DIRT,0xcdb789));
 }
 for(int s:{-1,1}){
  if(!west&&s<0){
   b.rect({0,-63.4,.093},X*42.1,Y*9.23,mat);
   b.rect({0,-58.8,.101},X*52.15,Y*.081,line);
   continue;
  }
  for(int q:{-1,1}){
   V a(q*22.35,59.0*s,.107),x(q*1.574,56.3*s,.107),y(4.5*q,s*74.415,.107);
   m.tri(a,x,y,M(DIRT,q>0?0x687a46:0xc2aa76));
   arc(m,a,1.049,.24,line,0,tau,24);
   flat(m,a,x,.085,line);flat(m,a,y,.085,line);
  }
 }
 // Pitch turf with alternating mower passes and painted regulation lines
 for(int k=-10;k<10;k++){
  u32 c=east?(k%2?0x699043:0x527136):west?(k%2==0?0x708a39:0x89a24a):(k%2==0?0x3d662d:0x365f2d);
  for(int i=0;i<2;i++){
   float y=(k+.25+.5*i)*5.441;
   b.rect({0,y,z0},X*68.42,Y*2.723,M(TURF,shade(c,west?1.f:i?.966:1.034)),61.8,2.679,k*.17,y*.517);
  }
 }
 b.rect({0,0,.142},X*66.347,Y*.122,line);
 arc(b,Z*.142,9.15,.122,line,0,tau,96);
 m.pole(Z*.142,.008,.194,line,14);
 for(int s:{1,-1}){
  V c(0,52.25*s,.143);
  b.rect(c,X*66.34,Y*.119,line);
  b.rect({33.164*s,0,.143},X*.123,Y*104.5,line);
  for(int j=0;j<2;j++){
   float w1=j?18.32:40.34,l1=j?5.5:16.50;
   b.rect(c-Y*l1*s,X*w1,Y*.118,line);
   for(int p:{-1,1})b.rect(c+V(.5*p*w1,-.5*s*l1,0),X*.119,Y*l1,line);
  }
  arc(b,{0,41.25*s,.145},9.15,.117,line,s>0?PI+.645f:.645f,1.8515,32);
  m.pole({0,41.25*s,.143},.011,.162,line,12);
  net(t,c,7.32,2.44,2.192,s);
  for(int j:{-1,1}){
   V p(j*33.26,52.32*s,.144);
   arc(m,p,1.05,.119,line,atan2f(-s,-j)-PI*.25,PI*.5,12);
   m.pole(p,1.612,.021,line,6);
   d.fx=fxcode(1,.52);
   d.tri(p+Z*1.613,p+Z*1.339,p+Z*1.548+V(.38,.157,0),M(CLOTH,0xf4ad0f));
   d.fx=0;
   if(!west&&!east)lamps(t,{j*47.347,67.58*s,.086},24.902,-j);
  }
 }
 if(!west&&!east){
  b.rect({0,105.25,.092},X*98.82,Y*21.1,M(SPORT,0x377347));
  for(int i:{-1,1})m.rect({i*38.31,105.25,.102},X*.11,Y*20.83,line);
  m.rect({0,115.26,.108},X*76.62,Y*.111,line);
  b.block(0,-92.331,2.168,14.752,1.027,8.141,M(PANEL,0xbcc0bc));
  for(float f:{-5.41f,5.41f})b.pole({f,-92.33,.038},2.4,.271,frg,9);
  m.rect({0,-91.746,6.23},X*14.29,Z*7.566,M(SCREEN,0x253138));
 }
 t.reset();
}
#include "grandstand.hpp"
void ballcourts(Parts&out){
 ifstream f("courts.dat");int k,type;float x,y,w,h,a;
 while(f>>k>>type>>x>>y>>w>>h>>a){
  Trio t(out,{x,y},487,123);auto&b=t.b;auto&m=t.m;auto&d=t.d;
  t.set(Transform({x,y},a));
  bool west=x<0;
  u32 col=type==3?carpet:west?((x>-655&&y<402)?azure:tennis):M(ASPHRED,0x467c9e);
  u32 apron=type==3?M(TURF,0x568346):west?redT:M(ASPHRED,0x4285b6);
  if(!west&&type==1&&x>429&&x<501){col=M(ASPHRED,0xcd5559);apron=M(ASPHRED,0xe28385);}
  if(!west&&type==2&&x>429&&x<501){col=M(ASPHRED,0x2970b0);apron=M(ASPHRED,0x87a0b1);}
  b.rect(Z*.068,X*(w+2.554),Y*(h+2.68),apron);
  b.rect(Z*.079,X*w,Y*h,col);
  b.rect(Z*.106,X*w,Y*.073,line);
  for(int j:{-1,1}){
   V at(0,h*.5*j,.107);
   b.rect(at,X*w,Y*.073,line);
   b.rect({w*.5*j,0,.106},X*.076,Y*h,line);
   if(type==2){
    V arcC=at-Y*1.615*j;
    arc(m,arcC,6.34,.066,line,j==1?PI:0,PI,42);
    for(int s:{-1,1})m.rect(at+V(6.34*s,-.807*j,0),X*.068,Y*1.615,line);
    V q=at-Y*5.657*j;
    m.rect(at+V(0,-2.817*j,-.015),X*4.807,Y*5.63,west?redT:M(ASPHRED,0x74a5bc));
    m.rect(q,X*4.84,Y*.073,line);
    for(int s:{-1,1})m.rect(at+V(2.376*s,-2.817*j,0),X*.067,Y*5.63,line);
    arc(m,q,1.81,.064,line,0,tau,33);
    V stand=at+Y*j*.929;
    u32 blue=M(PAINT,0x1b666b);
    V tip=at+V(0,-1.144*j,3.154);
    m.beam(stand,stand+V(0,-.35*j,2.432),.199,.208,blue);
    m.beam(stand+V(0,-.35*j,2.432),tip,.166,.177,blue);
    m.beam(tip+V(0,1.281*j,-.17),tip,.119,.121,blue);
    m.box(tip+Z*.316,{1.783,.061,1.069},M(GLASSGREEN,0x8fa6a4));
    for(int s:{-1,1}){
     m.box(tip+V(0,0,.316+.517*s),{1.801,.122,.064},frw);
     m.box(tip+V(.875*s,0,.316),{.057,.115,1.09},frw);
     d.box(tip+V(.301*s,-.042*j,.205),{.044,.052,.414},frw);
     d.box(tip+V(0,-.042*j,.205+.195*s),{.641,.052,.042},frw);
    }
    V rim=tip+V(0,-.311*j,-.094);
    m.ring(rim,X,Y,.226,.018,M(PAINT,0xfc5324),19,5);
    for(int i=0;i<10;i++)d.tube(rim+polar(tau*i/10,.225),rim+polar(tau*i/10+.43,.157,-.348),.007,line,3);
   }else if(type==3){
    m.rect(at-Y*j*5.37,X*12.42,Y*.077,line);
    for(int s:{-1,1})m.rect(at+V(6.174*s,-2.678*j,0),X*.077,Y*5.37,line);
    arc(m,Z*.11,3.64,.076,line);
    net(t,at,3.82,2.05,.817,j);
   }else{
    m.rect(Y*j*(type==1?3.f:6.4f)+Z*.11,X*w,Y*.077,line);
    m.pole({j*(w*.5+.44),0,.09},type==1?2.55:1.1,.054,frw,8);
   }
  }
  if(type==1||type==4){
   float h1=type==1?2.443:1;
   m.beam({-w*.5-.414,0,h1},{w*.5+.414,0,h1},.041,.071,line);
   for(int i=0;i<10;i++)d.tube({-w*.5,0,h1-.09*i},{w*.5,0,h1-.09*i},.008,frb,4);
   for(float q=-w*.5;q<w*.5;q+=.169)d.pole({q,0,h1-.89},.899,.008,frb,3);
  }
  if(type==2)arc(m,Z*.112,1.77,.069,line,0,tau,40);
  t.reset();
 }
}
int main(){Pack p("athletic");Parts out(p);
 oval(out,Transform(V(573.94,220.37),.08*deg),false);
 oval(out,Transform(V(-708.21,451.17),14.64*deg),true);
 oval(out,Transform(V(1658.2,716.63),.042f*deg),false);
 Trio e(out,{1599,716,4},618,156);
 for(int j=0;j<7;j++){
  float x=1602-j*.88f;
  e.b.block(x,716.35f,.04,.893,56.75,(j+1)*.321,M(CONCRETE,0xb7af9f));
  for(int k=-33;k<34;k++){
   if(abs(k)%17<2)continue;
   V p(x,716.6f+k*.807f,(j+1)*.321f);
   e.m.box(p+Z*.17f,{.593,.551,.121},M(PAINT,0x315677));
   e.m.box(p+Z*.357f-X*.263,{.093,.551,.362},M(PAINT,0x41658b));
  }
 }
 for(int j:{-1,1})for(int k:{-1,1})lamps(e,{1656+j*47.7f,716.4f+k*67.51f,.086},24.902,-j);
 stand(out);ballcourts(out);
}
