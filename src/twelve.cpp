#include "park.hpp"
#include "westtrim.hpp"
// 西十二. Survey using the outline 98869688 / 1023153420 and university photographs of the September 2026 works.
const Transform wh(V(-608.34,44.14),13.91*deg);
const float floorZ=.49,fh=4.10,H=25.10;
u32 buff=M(PLASTER,0xe1c7b0),chest=M(PLASTER,0xa87661),cap=M(91,0x48494b),edge=M(METAL,0x363e42),white=M(PLASTER,0xeee8d7),roof=M(PLASTER,0xddd8cb),floorG=M(92,0xbab7ad);
void volume(Trio&t,float x,float y,float w,float dep,float h=H){
 auto&b=t.b;auto&m=t.m;
 b.block(x,y,0,w,dep,h,buff,31,.68f);
 m.block(x,y,.039,w+.08,dep+.08,.537,cap,15);
 for(int i=1;i<7;i++)for(float e:{.487f,-.578f}){
  float z=floorZ+fh*i+e;if(z<h+.46)m.block(x,y,z,w+.035,dep+.035,.178,chest,15);
 }
 b.block(x,y,h,w+.109,dep+.109,.223,roof);
 for(int s:{-1,1}){
  m.block(x+s*(w*.5-.135),y,h+.19,.27,dep,.71,buff);
  m.block(x,y+s*(dep*.5-.135),h+.19,w,.27,.71,buff);
  m.block(x+s*(w*.5-.135),y,h+.878,.356,dep,.103,roof);
  m.block(x,y+s*(dep*.5-.135),h+.878,w,.356,.103,roof);
 }
}
// Stacked louvred enclosures for the split air conditioning plant
void louvers(Trio&t,V p,float w=1.562){
 auto&m=t.m;auto&d=t.d;
 u32 deep=shade(edge,.75);
 m.box(p-Y*.352,{w,.704,1.948},deep,31);
 m.box(p+V(0,-.375,-.99),{w+.157,.786,.162},buff);
 for(float s:{-1.f,0.f,1.f})m.box(p+V(s*(w/2-.021),-.718,0),{.065,.052,2.018},edge);
 for(int i=-10;i<=10;i++){
  V v=p+V(0,-.765,i*.092f);
  d.obox(v,X*w,V(0,.079,.059),V(0,-.029,.038),M(STEEL,0x56616a));
  for(int s:{-1,1})d.box(v+V((w/2+.008)*s,.386,0),{.038,.725,.059},M(STEEL,0x505961));
 }
}
void portal(Trio&t,int sign){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 // Front is local -y, back along +y
 Transform base=wh.then(Transform({87.22f*sign,sign>0?1.51f:.61f,0},sign*PI*.5));
 t.set(base);
 for(int s:{-1,1}){
  float w=(s==sign?25.43:28.39)-13.64;
  volume(t,s*(13.64+w/2.f),8.18,w,16.36);
  volume(t,s*9.366,12.85,8.113,22.74);
  b.block(s*13.242,.948,.014,4.89,2.068,13.868,buff);
  m.block(s*13.242,.948,.014,4.96,2.152,.572,cap);
  for(int i=0;i<6;i++){
   float z=floorZ+fh*i+2.014;
   for(float a:{2.25f,w-1.79f}){
    V p(s*(a+13.64),-.014,z);
    pane(t,p,1.122,2.343,2,2,edge,2,.039,1);
    louvers(t,p+Z*1.602,1.531);
   }
   for(float a:{-.72f,.72f})pane(t,{s*(9.36f+a),1.469,z},1.19,1.92,2,2,edge,1,.053,1);
   if(i==0||i==1)for(float a:{.487f,-.578f})m.block(s*13.244,.939,floorZ+(i+1)*fh+a,4.94,2.106,.179,chest,3);
  }
  t.set(base.then(Transform({s*5.302f,0,0},-s*PI*.5f)));
  for(int f=0;f<6;f++){
   float z=floorZ+fh*f;
   for(int j=0;j<4;j++)m.box({-s*(4.6f+j*5.84f),-.014,z+3.54f},{.47,.044,.41},M(METAL,0x687274));
   if(f<2)for(int j=0;j<4;j++)d.box({-s*(3.66f+j*5.84f),-.062,z+1.73f},{.019,.147,3.42},shade(buff,.894));
  }
  t.set(base);
 }
 b.block(0,.938,10.08,28.49,2.109,3.842,buff);
 for(float z:{11.236f,12.571f})m.block(0,.938,z,28.543,2.156,.199,chest,15);
 m.block(0,.938,13.88,28.61,2.207,.151,roof);
 for(int j=-8;j<=8;j++)m.block(j*.605,1.045,13.987,.124,2.003,.123,roof);
 // Projecting steel grid and glazing above the entry steps
 for(int j=-6;j<=6;j++){
  V a(j*.857,19.983,4.09),y(0,4.875,.32);
  m.beam(a,a+y,.081,.159,edge);
  if(j!=6)m.quad(a+Z*.025,a+X*.857+Z*.025,a+X*.857+y+Z*.025,a+y+Z*.025,M(GLASSGREEN,0x809692));
  if(j%3==0)m.tube(a+Y*.24,a+V(0,4.68,1.65),.027,edge,6);
 }
 for(int j=0;j<=5;j++)m.box({0,19.983f+j*.96f,4.09f+j*.063},{10.46,.095,.11},edge);
 // Glazed bridges and through-passage on the lowest floor
 for(int i=1;i<=6;i++){
  float z=floorZ+i*fh;
  b.block(.013,35.935,z-.398,23.118,21.511,.422,buff);
  m.block(0,35.928,z-.174,22.772,21.59,.171,chest);
  if(i<6){
   pane(t,{0,25.073,z+1.844},19.9,3.693,16,3,edge,3,.081,1);
   for(float v:{-8.6f,-5.49f,5.49f,8.6f})m.box({v,24.938,z+1.978},{.32,.574,3.915},white);
   if(i==3||i==5)b.block(0,24.987,z-.51,22.69,.54,1.01,buff);
  }
 }
 // Covered passage with lights and an open route to the courtyard
 for(int s:{-1,1}){
  b.block(8.09*s,34.912,floorZ,6.08,23.434,fh-.335,shade(buff,.83f));
  b.block(12.15*s,32,0,9.9,32.8,H,buff);
  t.set(base.then(Transform({s*5.047f,23.17,0},-s*PI*.5)));
  for(int j=0;j<4;j++){
   V center(-s*(3.15+j*5.831),0,1.992);
   pane(t,center,3.803,2.883,4,2,edge,2,.067,1);
   d.box(center+V(0,-.127,1.66),{1.41,.093,.293},edge);
   lettering(d,"hallway",center+V(0,-.18,1.66),.87,.153,.004,frw);
   for(int r:{-1,1})d.tube(center+V(.086*r,-.204,-.674),center+V(r*.086,-.204,.29),.019,frg,6);
  }
  t.set(base);
  m.block(s*4.442,35.768,.51,.476,21.627,.416,cap);
  m.block(s*4.442,35.768,.916,.541,21.688,.076,pearl);
  for(float y:{24.776f,30.316f,35.706f,41.183f,46.46f}){
   b.block(s*4.697,y,.46,.63,.607,4.0,buff);
   m.block(s*4.697,y,.475,.698,.67,.52,cap);
   m.block(s*4.697,y,3.85,.694,.671,.37,chest);
  }
 }
 m.block(0,35.62,4.093,9.96,21.407,.143,M(PAINT,0xb1a590));
 for(int j=-8;j<=8;j++)d.box({j*.603,35.63,4.044},{.032,21.409,.074},frw);
 for(int j=0;j<36;j++)d.box({0,25.116+j*.596,4.055},{9.744,.036,.084},frw);
 for(int j=0;j<6;j++)for(int s:{-1,0,1})m.block(s*3.016,26.62+j*3.583,3.982,.574,.543,.108,M(LAMP,0xffedc7));
 b.block(0,24.249,.056,21.755,44.785,.435,floorG);
 for(int s:{-1,1}){
  for(float x:{2.815f,4.387f,5.148f})m.rect({x*s,24.247,.499},X*.237,Y*44.731,cap);
 }
 for(int j=0;j<8;j++)m.rect({0,2+j*5.836,.498},X*10.51,Y*.221,cap);
 for(int k=0;k<3;k++){
  float y=1.54-k*.383;
  m.block(0,y,.028,11.121,.498,.459-.15*k,rock);
  m.block(0,y-.221,.445-.15*k,11.118,.1,.047,shade(rock,.586f));
 }
 if(sign==1)wayfinding(t);
 // Inner view of the bridge from the atrium
 t.set(base.then(Transform({0,46.611},PI)));
 for(int i=1;i<6;i++){
  float z=floorZ+i*fh;
  pane(t,{0,4.189,z+1.864},12.54,3.62,11,3,edge,2,.093,1);
  if(i>=4)pane(t,{0,0,z+1.86},12.37,3.6,12,3,edge,0,.063,1);
  if(i<4)handrail(m,{-5.56,0,z},{5.56,0,z},1.103,.86,edge,4);
  if(i==3||i==4)m.block(0,.052,z-.58,21.661,.47,1.215,buff);
  for(int s:{-1,1}){
   b.block(s*8.531,2.391,z,5.527,5.18,fh,buff);
   for(int j=0;j<2;j++)pane(t,{s*(8+j*1.04f),-.219,z+1.887},.57,2.64,1,2,edge,2);
   m.block(s*8.531,.046,z+.087,5.63,.606,.232,chest);
  }
 }
 t.reset();
}
void wing(Trio&t,int s){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 Transform base=wh.then(Transform(O,s==1?PI:0));
 t.set(base);
 for(float r:{-1.f,1.f})volume(t,r*48.5,-19.235,45.37,15.331);
 volume(t,0,-23.856,54.044,16.51,H+2.211);
 for(int j=0;j<6;j++){
  float z=floorZ+fh*j;
  for(int o:{-1,1}){
   for(int k=0;k<8;k++){
    float x=o*(29.611+k*5.354);
    pane(t,{x,-26.91,z+2.118},4.094,2.294,5,2,edge,0,.053,1);
    m.block(x,-26.98,z+.88,4.277,.173,.159,white);
    if(j<4)m.block(x,-27.6,z+2.372,.279,1.451,3.574,white);
   }
   for(int k=0;k<4;k++)pane(t,{o*(3.244+k*6.182),-32.126,z+2.134},4.766,2.17,5,2,frb,1,.059,1);
   for(int x:{33,50,66}){
    m.block(o*x,-27.329,z+.07,.391,.578,4.12,edge);
    louvers(t,{o*x,-27.564,z+1.99},1.49);
   }
  }
 }
 for(int r:{-1,1})for(int j=0;j<4;j++){
  float x=r*(32.49+j*10.51);
  m.block(x,-28.539,0,.758,.834,17.34,white);
  for(int k=1;k<=4;k++)m.block(x,-28.497,fh*k,10.416,.825,.745,white);
 }
 for(int k=-4;k<=4;k++){
  m.block(k*6.088,-33.782,.078,.817,.777,20.61,white);
  for(int j=0;j<4;j++)m.block(k*6.088,-33.133,fh*(j+1),6.118,1.976,.616,white);
 }
 for(int j=0;j<18;j++){
  V h(rr(-62,62),rr(-24.84,-18.06),H+3.15);
  if(abs(h.x)>27)h.z=H+.25;
  m.pole(h,.356,.081,frg,8);
  m.orb(h+Z*.371,{.222,.222,.082},frw,8,4);
 }
 for(int j=-3;j<=3;j++){
  V h(j*3.951,-23.5,H+2.46);
  m.box(h+Z*.606,{1.164,.921,1.206},frw);
  for(int i=0;i<2;i++)d.pole(h+V(i*.514-.253,0,1.212),.063,.228,edge,12);
 }
 for(int j=0;j<6;j++)m.box({0,-13.32,5.16f+j*fh},{51.5,4.49,.399},buff);
 // courtyard gallery
 t.set(wh.then(Transform({0,s>0?1.14f:.69f,0},s<0?PI:0)));
 for(int i=0;i<6;i++){
  float z=floorZ+fh*i;
  for(int k=-6;k<=6;k++){
   V p(k*5.852,11.75,z+2.08);
   if(i==0){
    m.box(p,{.697,.712,4.23},buff);
    m.box(p-Z*1.827,{.777,.801,.491},cap);
    pane(t,p+Y*2.221,5.685,3.451,5,2,edge,2,.053,1);
   }else{
    m.block(p.x,13.585,z,5.872,4.325,fh,buff);
    for(int j:{-1,1})pane(t,p+V(j*1.44,-.33,0),2.26,2.778,3,2,edge,1,.049,1);
    louvers(t,p+V(.01,-.416,1.906),1.49);
   }
  }
  m.block(0,11.322,z+fh-.48,78.04,1.11,.747,buff);
  m.block(0,11.322,z+fh-.446,78.04,1.168,.122,chest);
 }
 t.reset();
}
void palm(Mesh&m,V p,float h){
 V top=p+Z*h;
 m.frustum(p,top,.146,.174,M(BARK,0x6f4f36),8);
 for(float z=.24;z<h;z+=.157)m.pole(p+Z*z,.043,.18,M(BARK,0x594430),7);
 for(int i=0;i<36;i++){
  float a=i*2.399,h0=rr(.47,1.23)*i/36;
  V ax=polar(a),side=ax.perp();
  V start=top+ax*.575f+Z*(-.247+h0*1.59);
  m.tube(top,start,.021,M(CLOTH,0x69712b),4);
  for(int j=-11;j<=11;j++){
   float f=j/11.f,sx=rr(.81,1.31)*(1-.23*abs(f));
   V q=start+(polar(a+f*1.03f)+Z*(h0-.28))*sx;
   V q2=q+ax*.12+Z*(-.74+rr(-.131,.175)+h0*.71);
   u32 col=M(TURF,choose({0x355020,0x587431,0x435627,0x6a7938,0x4c6d25,0x405923}));
   m.tri(start,q+side*.051,q-side*.051,col);
   m.tri(q+side*.051,q2,q-side*.051,col);
  }
 }
}
void court(Trio&t){
 t.set(wh);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 granite=M(91,0x6b7373);
 b.block(0,.9,.02,82.214,31.201,.468,floorG);
 for(int j=-20;j<=19;j++)for(int i=-12;i<14;i++){
  float x=2.047*j,y=i*.901;
  V a(x,y,.491);
  if(j%2==0)m.tri(a,a+Y*.901,a+Y*.45+X*2.047,granite);
  else m.tri(a+X*2.047,a+X*2.047+Y*.901,a+Y*.45,granite);
 }
 for(int side:{-1,1}){
  V p(0,.82+side*10.86,.498);
  m.rect(p,82.0*X,Y*.94,cap);
  m.rect(p-Y*.875,82.0*X,Y*.165,granite);
 }
 // one-sided covered colonnade and pitched glass roof as seen looking east
 for(int j=-7;j<=7;j++){
  V p(j*5.388,-7.681,.491);
  b.box(p+Z*1.922,{.61,.61,3.902},buff);
  m.box(p+Z*.359,{.693,.679,.687},cap);
  for(int r=0;r<3;r++){
   V h=p+Z*4.476+X*((r-1)*1.796)-Y*1.791;
   for(int side:{-1,1}){
    V a=h+Y*side*1.331;
    m.quad(h-X*.9+Z*.539,h+X*.9+Z*.539,a+X*.9,a-X*.9,M(GLASSGREEN,0x688383));
    m.beam(h-X*.9+Z*.544,a-X*.9,.074,.076,edge);
    m.beam(a-X*.9,a+X*.9,.081,.141,edge);
   }
  }
 }
 for(float y:{-11.47f,-7.67f}){
  b.block(0,y,4.049,80.56,1.122,.909,buff);
  m.block(0,y,4.791,80.59,1.23,.134,chest);
 }
 V box(0,4.55,.512);
 m.box(box,{12.02,10.172,.079},M(DIRT,0xa18d65));
 for(V p:vector<V>{{-4,2.8},{-1.8,5.1},{1.1,6.2},{3.41,3.73},{4.1,7.41}})palm(m,p+Z*.545,rr(2.97,4.72));
 m.block(0,4.095,.528,.97,1.44,1.26,cap);
 for(int s:{-1,1})m.beam({0,4.13,1.746},{s*.519f,4.13,2.837},.67,.102,brass);
 V pool(0,-3.769,.53);
 m.box(pool,{12,5.74,.155},cap);
 m.rect(pool+Z*.081,X*11.2,Y*4.726,M(MIRROR,0x2c4c47));
 for(int s:{-1,1}){
  float x=5.83*s;
  float y=-3.71+s*2.697;
  m.block(x,-3.71,.572,.301,5.36,.172,rock);
  m.block(0,y,.583,11.9,.28,.181,rock);
  handrail(m,{x,-6.43,.747},{x,-1.04,.747},.67,1.163,edge,3);
  handrail(m,{-5.78,y,.749},{5.78,y,.749},.67,1.174,edge,3);
 }
 for(int s:{-1,1}){
  m.block(s*32.27,8.69,.488,13.188,3.932,.594,rock);
  m.block(s*32.27,8.69,1.067,12.764,3.413,.097,M(DIRT,0x734620));
  for(int k=0;k<21;k++)m.orb({s*32.27+rr(-5.51,5.51),rr(7.513,9.81),1.637},{1.113,1.19,rr(.594,1.63)},M(TURF,choose({0x385224,0x486832,0x2e4217})),7,5);
 }
 t.reset();
}
// Stone base and the silhouette of the stationary bronze casting in the courtyard
void avenue(Trio&t,Parts&out){
 t.set(wh);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 V c(103.52,1.704,.116);
 b.block(109.7,1.606,-.067,45.32,20.432,.169,M(92,0xc1b399));
 for(int j=0;j<6;j++){
  float r=2.041+j*.895;
  for(int s:{-1,1}){
   m.rect(c+X*s*r,X*.236,Y*(r*2),cap);
   m.rect(c+Y*s*r,X*(r*2+.22),Y*.254,cap);
  }
 }
 for(int s:{-1,1}){
  for(int j=0;j<2;j++)for(int k=0;k<5;k++){
   V p(91.41+j*19.541,1.61+s*(1.963+k*3.991),.11);
   if((p.y-1.72)*s>10.226)continue;
   m.rect(p,X*3.35,Y*3.391,M(92,0x989794));
  }
  m.rect(c+Y*s*7.76,X*4.12,Y*1.99,M(BRICKPAVE,0x986b56));
  for(int k=0;k<7;k++)m.rect({89.9+k*6.336,1.58+s*10.266,.057},X*5.67,Y*.251,rock);
  b.block(108,1.596+s*13.208,0,38.482,6.172,.035,M(GRASS,0x5c7332));
  hedge(out,wh.at({107,1.606+s*17.039,.52}),{39.153,1.109,1.131},0x455125,13.91*deg,.7);
  t.set(wh);
 }
 ceramics(t);
 // Simplified folds and patina in the distance
 u32 bronze=M(METAL,0x384f45),patina=M(METAL,0x38564d);
 m.box(c+Z*.086,{2.98,2.98,.172},cap);
 m.box(c+Z*.95,{1.93,1.99,1.65},M(91,0xadada7));
 m.box(c+Z*1.771,{2.114,2.171,.18},cap);
 m.box(c+Z*1.936,{1.718,1.761,.158},bronze);
 auto robe=[](float u,float v){
  float r=.881-.56f*v+.08f*sinf(5.41*u+v*1.77)+.084*sinf(8.17*u+v*1.56)+v*.11;
  return V(.85*r*cosf(u)-.136*(1-v),sinf(u)*r,2.014+v*2.52);
 };
 for(int j=0;j<58;j++)for(int k=0;k<10;k++){
  float u=tau*j/58,v=.1f*k;
  m.quad(c+robe(u,v),c+robe(u+tau/58,v),c+robe(u+tau/58,v+.1),c+robe(u,v+.1),shade(bronze,rr(.86,1.081)));
 }
 m.orb(c+V(.01,0,4.68),{.306,.272,.395},bronze,19,14);
 m.orb(c+V(-.19,0,4.997),{.225,.218,.132},patina,16,9);
 m.orb(c+V(.28,0,4.39),{.21,.223,.453},patina,18,9);
 for(int s:{-1,1}){
  m.orb(c+V(.004,.392*s,3.917),{.423,.322,.552},bronze,16,11);
  m.orb(c+V(.477,.337*s,3.511),{.401,.357,.536},patina,15,10);
  m.tube(c+V(.743,.52*s,3.656),c+V(.59,.08*s,3.921),.154,bronze,14);
 }
 t.reset();
}
int main(){
 Pack p("twelve");Parts out(p);
 Trio t(out,wh.p,717,235);
 for(int s:{1,-1}){portal(t,s);wing(t,s);}
 court(t);avenue(t,out);
}
