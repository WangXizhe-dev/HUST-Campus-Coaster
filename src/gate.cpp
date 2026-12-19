#include "architecture.hpp"
u32 white=M(PLASTER,0xe3e0d6),steel=M(STEEL,0xc5cfd4),gold=M(GOLD,0xeab85c),redsky=M(GLAZE,0xa54940),ground=M(92,0xbab1a0),lineMat=M(91,0x8a6153),slate=M(TILE,0xb6b7b3);
void flagpole(Parts&parts){
 V p(0,16.7,.113f);
 Trio t(parts,p);t.set(Transform(p));
 Mesh&m=t.m;
 m.block(0,0,0,3.32,3.32,.18,M(GLAZE,0x6d4a40));
 m.block(0,0,.18,2.91,2.91,.18,M(GLAZE,0x915d4a));
 m.block(0,0,.36,2.56,2.56,.165,M(GLAZE,0xaa715e));
 for(int k=0;k<4;k++){
  float a=k*PI*.5f;
  V v=polar(a,1.39f),u=unit(v.perp());
  for(int x=0;x<3;x++){
   V q=v+u*(x-1)*1.39f;
   if(k==3&&x==1)continue;
   m.pole(q,.885,.067,gold,12);m.pole(q,.36,.104,gold,12);
   m.orb(q+Z*.916,V(.082),gold);
  }
  if(k!=3)for(float h:{.57f,.8f})m.tube(v-u*1.39f+Z*h,v+u*1.39f+Z*h,.032,gold);
 }
 t.b.frustum(Z*.496,Z*24.55,.159,.053,steel,16,2);
 m.orb(Z*24.615,V(.087),gold);
 m.pole(Z*.52,.3,.23,steel,16);
 m.tube(V(.082,0,.823),V(.082,0,24.46),.009,frw,5);
 for(int i=0;i<3;i++)m.pole(Z*(4.5+i*6),.072,.152-i*.022,steel,12);
 Mesh&f=parts.at(p,1240,ALPHA);
 int n=44,ny=18;
 for(int j=0;j<=ny;j++)for(int i=0;i<=n;i++){
  float u=float(i)/n,v=float(j)/ny;
  V q=p+V(.091f+u*3.76,.927*u-.065*u*v,24.23f-v*2.6f-.24f*u);
  f.fx=fxcode(2,u,v);
  u32 k=f.vert(q,unit(V(.24f,-1,.04f)),M(FLAG),.001+u*.998,.001+v*.998);
  if(i&&j)f.qidx(k-n-2,k-n-1,k,k-1);
 }
 f.fx=0;t.reset();
}
void plaque(Parts&parts){
 Trio t(parts,O);
 auto&m=t.b;
 // raked granite stele
 float r=.355f;V up(0,sinf(r),cosf(r)),front(0,-cosf(r),sinf(r));
 V p=V(0,-.32,.267)+up*.803f;
 u32 stone=M(91,0x75322f),edge=M(91,0x582a26);
 m.block(0,.403,.004,12.33,1.16,.21,edge);
 m.obox(p-front*.209,X*12.65,up*1.643,front*.387,edge);
 m.obox(p,X*12.7,up*1.67,front*.076,stone);
 for(int i=1;i<6;i++)t.d.obox(p+X*((i-3)*12.7/6)+front*.0385,X*.008,up*1.636,front*.003,edge);
 lettering(t.m,"emblem",p-X*4.011+up*.14f+front*.049f,2.19f,1.055f,.082f,gold,X,up,M(GOLD,0x84511f));
 lettering(t.m,"HUST",p+X*1.425+up*.19f+front*.049f,6.91,.951,.084,gold,X,up,M(GOLD,0x895427));
 lettering(t.d,"english",p+X*1.427-up*.485f+front*.051f,7.41,.166,.036,gold,X,up);
 hedge(parts,{0,2.342,1.059},{19.62,3.126,2.068},0x304824);
 for(int i=-2;i<=2;i++){
  V q(i*2.71f,-1.55f,.064);
  t.m.box(q,{.235,.23,.15},frb);
  t.m.pole(q,.192,.044,frb);
  t.m.obox(q+Z*.219,X*.335,V(0,.186,-.125),V(0,.073,.104),frb);
  t.m.obox(q+Z*.279+Y*.041,X*.282,V(0,.157,-.107),V(0,.009,.012),frw);
 }
}
void booth(Parts&out,int a){
 V p(19.95f*a,1.49);
 Trio t(out,p);t.set(Transform(p,a>0?0:PI));
 auto&b=t.b;auto&m=t.m;
 u32 tile=M(EVEN,0xcccac6);
 b.block(1.85,0,.06,4.75,5.12,3.21,tile);
 for(int i:{-1,1}){
  m.block(-3.635,i*2.313,.062,.43,.42,3.27,tile);
  m.block(-3.635,i*2.313,.06,.47,.46,.263,M(GLAZE,0x77716d));
 }
 m.block(.29,0,.05,8.33,5.26,.155,slate);
 b.block(.38,0,3.212,8.61,5.65,.306,tile);
 m.block(.38,0,3.515,8.73,5.8,.124,white);
 m.block(.38,0,3.625,8.5,5.58,.121,M(TURF,0x797935));
 m.block(.38,0,3.051,8.36,5.37,.168,tile);
 for(int j:{0,1}){
  t.set(Transform(p,a>0?0:PI).then(Transform(V(1.82f,j?2.56f:-2.56f),j?PI:0)));
  pane(t,{0,0,1.69},3.16,1.422,4,2,frw,3,.048,1);
  m.box({0,-.145,.934},{3.44,.238,.107},white);
 }
 for(int j:{0,1}){
  t.set(Transform(p,a>0?0:PI).then(Transform(V(j?4.225f:-.525f,0,0),j?PI*.5:-PI*.5)));
  pane(t,{-.652,0,1.66},1.91,1.39,2,2,frw,3,.06,1);
  pane(t,{1.225,0,1.368},1.209,2.323,1,2,frb,2,.056,1);
  m.box({1.66,-.24,1.271},{.051,.062,.54},steel);
 }
 t.reset();
}
void plazaLamp(Mesh&m,V p){
 u32 paint=M(PAINT,0xe4e3dc);
 m.pole(p,.263,.195,slate);m.frustum(p,p+Z*5.994,.104,.061,paint,11);
 for(int j=0;j<6;j++){
  V u=polar(j*tau/6);
  vector<V> line={p+u*.156,p+u*.15+Z*3.94f};
  for(int k=0;k<=9;k++){
   float a=PI*.5f*k/9;
   line.push_back(p+u*(.16f+.715f*(1-cosf(a)))+Z*(4.26f+.96f*sinf(a)));
  }
  m.curve(line,.034,paint,7);
  V q=p+u*.87+Z*5.22f;
  m.pole(q,.129,.075,paint,9);
  m.orb(q+Z*.253f,V(.182),M(LAMP,0xffdc84),10);
 }
 m.orb(p+Z*6.09f,V(.233),M(LAMP,0xffdb89),12);
 for(float z:{.68f,2.59f,4.09f})m.pole(p+Z*z,.078,.192,paint,9);
}
void forecourt(Parts&out){
 Mesh&m=out.at({0,54},2000);
 Mesh&d=out.at({0,53},385);
 // fan-shaped motif in polished warm stone
 m.rect({0,69.97,.097},X*42,Y*131,ground);
 m.rect({0,17.475,.099},X*57,Y*25,ground);
 m.rect({0,150,.10},X*20,Y*54,ground);
 m.rect({0,-10,.068},X*58,Y*31,M(SLAB,0xc2baaf));
 m.quad({-15,-24,.091},{15,-24,.091},{9.88,4.65,.091},{-9.88,4.65,.091},M(GRASS,0x758345),31,26);
 for(int j:{-1,1}){
  kerb(m,{15*j,-24,.067},{9.88*j,4.65,.067},.17,.102,slate);
  kerb(m,{-.015,-24,.067},{j*15,-24,.067},.17,.126,slate);
  for(int i=0;i<5;i++)plazaLamp(d,{20.03*j,44+i*18.3,.092});
  for(int i=0;i<3;i++){
   float a=i*.56+.22;
   V u(cosf(a)*j,sinf(a));
   V p=V(0,5,.114f);
   m.beam(p+u*10.24,p+u*26,.38,.006,lineMat);
   if(i==2)continue;
   for(int k=0;k<6;k++){
    V q=p+u*(11.15+k*2.54);
    if(distRoute(q)<2.9)continue;
    d.pole(q,.13,.171,darkM,12);
    d.pole(q,.57,.072,steel,12);
    d.pole(q+Z*.447,.082,.076,M(PAINT,0xf4e9b8),12);
    d.orb(q+Z*.57,{.072,.072,.034},darkM,12);
   }
  }
  booth(out,j);
  for(int k=0;k<2;k++)m.rect({j*(6.57f+13.97f*k),72.83,.12},X*(k?.72f:.46f),Y*88.89,lineMat);
 }
 for(float r:{10.43f,16.06f,21.84f,26.43f}){
  V p(0,5,.123f);
  for(int j=0;j<132;j++){
   float a=j*PI/132,b=a+PI/132;
   m.quad(p+polar(a,r-.177),p+polar(a,r+.177),p+polar(b,r+.177),p+polar(b,r-.177),lineMat);
  }
 }
 for(int i=0;i<9;i++){
  float y=32.61+i*9.166;
  m.rect({0,y,.117},X*7.23,Y*4.051,lineMat);
  m.rect({0,y+4.57f,.133},X*41.03,Y*.392,lineMat);
 }
 m.rect({0,5,.114},X*52,Y*.364,lineMat);
 for(int j=0;j<3;j++)m.rect({0,7+j*.43,.123},X*50,Y*.076,lineMat);
 flagpole(out);
}
// Broad carved forms of the stationary white stone landmark in the plaza.
#include "whitecarving.hpp"
void oldSquare(Parts&out){
 V p(0.148,122.327,.105);
 Trio t(out,p); t.set(Transform(p));
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 paved=M(GLAZE,0x9c6652);
 u32 cool=M(EVEN,0xb6afa2), marble=M(96,0xecebe6);
 for(int j=0;j<7;j++){
  float a=9.85-.34*j;
  m.block(0,0,.144*j,a*2,a*2,.151,paved);
 }
 m.block(0,0,1.009,14.85,14.85,.046,M(EVEN,0xc69c89));
 for(int i:{-1,1}){
  for(int s:{-1,1}){
   m.block(i*6.42,s*8.55,0,6.31,2.52,1.15,cool);
   m.block(i*8.55,s*5.38,0,2.52,3.94,1.15,cool);
   m.block(i*6.42,s*8.55,1.15,6.43,2.68,.08,slate);
   m.block(i*8.55,s*5.38,1.15,2.68,4.03,.08,slate);
  }
 }
 m.block(0,0,1.05,8.6,7.73,.38,slate);
 m.block(0,0,1.43,8.72,7.92,.127,white);
 m.block(0,0,1.557,8.5,7.6,.17,M(DIRT,0x544428));
 for(int j=0;j<1250;j++){
  V a(rr(-4.05,4.05),rr(-3.61,3.61),1.733);
  if(abs(a.x)<2.13&&abs(a.y)<1.83)continue;
  d.orb(a,V(rr(.088,.193)),M(TURF,choose({0x70542f,0x56571d,0x556526})),5,3);
  if(rn()<.83)d.orb(a+Z*.132,V(.075,.075,.063),M(CLOTH,choose({0xe25b68,0xbd525a,0xd83a30,0xffd694})),5,3);
 }
 b.block(0,0,1.535,4.9,4.32,.39,M(GLAZE,0x884635));
 b.block(0,0,1.925,4.32,3.81,.213,M(GLAZE,0xb76750));
 for(int i=0;i<4;i++){
  V a=polar(PI*.5*i),n=a.perp();float w=i%2?1.80f:2.04f,h=i%2?2.04f:1.80f;
  b.quad(-a*w-n*h+Z*2.138,a*w-n*h+Z*2.138,a*(w-.265)-n*(h-.214)+Z*7.21,-a*(w-.265)-n*(h-.214)+Z*7.21,M(91,0x955945));
 }
 b.block(0,0,7.21,3.57,3.21,.192,M(EVEN,0xb97864));
 b.block(0,0,7.393,3.26,2.9,.135,M(EVEN,0xb87b64));
 carving(t,marble);
 for(float z:{2.95f,3.98f,5.08f,6.10f,7.08f}){
  float h=1.801-(z-2.138)*.0422,w=2.044-(z-2.138)*.05228;
  m.box({0,0,z},{w*2+.009,h*2+.009,.021},M(91,0x6a3e31));
 }
 t.set(Transform({.121,99.8,.109}));
 u32 ox=M(PAINT,0x9a1622),navy=M(PAINT,0x203767);
 m.block(0,0,0,10.87,.84,.57,ox);
 m.block(0,0,.57,10.45,.56,.083,frw);
 for(int k=0;k<2;k++){
  V p((k?1:-1)*2.853,-.134,1.051);
  string text=k?"mottoB":"mottoA";
  lettering(m,text,p,3.79,.804,.159,frw);
  lettering(m,text,p-Y*.161,3.712,.763,.044,navy);
 }
 V disc(0,-.19,1.348);
 m.tube(disc,disc+Y*.35,.846,frw,51);
 for(float r:{.789f,.766f,.574f})m.ring(disc-Y*.021,X,Z,r,.014,navy,54,5);
 lettering(m,"emblem",disc-Y*.028,.98,.49,.029,navy);
 lettering(m,"HUST",{0,-.426,.313},2.89,.419,.021,frw);

 t.reset();
 for(int i:{-1,1}){
  for(int s:{-1,1}){
   hedge(out,p+V(i*6.403,s*8.55,2.106),{6.51,2.76,2.25},0x3b511e);
   hedge(out,p+V(i*8.55,s*5.234,2.106),{2.78,4.01,2.27},0x425724);
  }
  for(int k=0;k<6;k++){
   V v(i*(13.71+k*1.55),134.15,.18);
   m.orb(v+Z*.14f,V(.233),cool,10,7);m.pole(v-Z*.06,.14f,.139,cool);
  }
 }
}
void south(Parts&out){
 u32 chalk=M(TILE,0xafa897), stone=M(PANEL,0xd1cbbb), band=M(SAND,0xd5cbb8);
 Wing central({.84,193.61},59.41,15.43,7,9,4.108,chalk,stone);
 central.doubleBay=true;
 central.make(out,5,1,.76f);
 Trio t(out,{0,180});auto&b=t.b;auto&m=t.m;auto&d=t.d;
 float top=central.top()+1.025;
 for(int s:{-1,1}){
  // stepped intermediate tower, cross corridor and H-shaped return
  Wing tr({.84+38.37*s,193.66},17.33,15.37,5,5,4.25,chalk,stone);tr.make(out,5,2,.54);
  Wing({.84+57.31*s,196.32},20.67,10.11,4,6,4.143,chalk,band).make(out,5,0,.52);
  Wing({.932+71.62*s,196.44},11.73,49.52,4,3,4.1,chalk,stone).make(out,10,0,.33);
  Wing({.932+81.47*s,166.562},31.39,11.24,4,8,4.11,chalk,stone).make(out,5+(s>0?8:2),2,.47);
  Wing({.932+81.47*s,226.49},31.39,10.93,4,8,4.13,chalk,stone).make(out,5+(s>0?8:2),2,.47);
  Wing({.934+106.11*s,166.93},18.41,22.51,4,4,4.462,chalk,stone).make(out,15,2,.3);
  Wing({.934+106.11*s,225.6},18.41,22.03,4,4,4.44,chalk,stone).make(out,15,2,.3);
  V cap=V(.84+22.95*s,193.7,top);
  b.box(cap+Z*1.209,{6.108,6.92,2.42},stone);
  m.box(cap+Z*2.389,{6.51,7.23,.211},slate);
  m.box(cap+Z*2.53,{6.75,7.4,.079},darkM);
  for(int j=-1;j<=1;j++){
   m.box(cap+V(j*1.56,-3.479,1.43),{.84,.14,1.22},glass());
   d.box(cap+V(j*1.56,-3.559,1.43),{.065,.1,1.27},frg);
  }
  V a0=cap+Z*2.57;
  float ht=s==-1?5.04f:4.08f;
  m.pole(a0,ht,.061,steel,9);
  for(int i=0;i<4;i++)m.pole(a0+Z*(.71f+i*.88f),.053,.116,darkM,8);
  if(s==1){
   for(int j=0;j<4;j++){
    V u=polar(j*PI*.5f);V q=a0+u*1.39f;
    d.tube(a0+Z*.53,q+Z*.68,.036,steel,6);
    m.box(q+Z*1.2,{.162,.23,1.62},frw);
   }
  }
  m.pole({s*13.f+1.08f,192,top},2.35,.071,frb);
  m.pole({s*13.f+1.08f,192,top},.42,.181,chalk,9);
  m.block(12.8*s+1,182,0,1.15,6.53,5.21,band);
 }
 for(float x=-27.f;x<=29;x+=3.94){
  m.box({x,200.63f,top+.24f},{.268,.239,.53},slate);
  d.tube({x,200.53f,top+.515f},{min(30.2f,x+3.94f),200.53f,top+.514f},.02,steel,5);
 }
 u32 base=M(EVEN,0x8a7861);
 for(int j=0;j<6;j++)m.block(1,180.68+j*.216,.149*j,23-j*.315,10.18-j*.411,.167,base);
 m.block(1,182.1,.932,21.9,7.43,.104,M(GLAZE,0x917c6b));
 for(int j=-2;j<=2;j++){
  float x=1+4.54*j;
  m.block(x,179.83,.717,.739,.925,4.31,base);
  m.block(x,179.83,.713,.942,1.094,.58,slate);
  m.block(x,179.83,4.587,.924,1.112,.405,base);
  pane(t,{x,185.82,2.708},3.99,3.343,4,2,frb,2,.094,1);
  d.box({x,185.641,2.21},{.728,.083,.058},gold);
 }
 m.block(1,182.1,4.837,23.47,7.56,.392,base);
 m.block(1,182.1,5.216,24.09,7.992,.211,slate);
 m.block(1,182.1,5.411,24.4,8.286,.156,steel);
 m.block(1,179.357,3.885,8.916,.53,.982,M(EVEN,0x887663));
 lettering(d,"S1",{1,179.069,4.36},2.761,.61,.044,M(GOLD,0xddbe7c));
 m.rect({.45,162,.118},X*26,Y*37,M(SLAB,0x9f9181));
 b.rect({1,141,.037},X*167,Y*11.73,pathMat);
 for(int i=0;i<13;i++)m.rect({1.f+(i-6)*.964,141,.06},X*.559,Y*9.47,white);
 for(int a:{1,-1}){
  for(int j=0;j<8;j++)m.rect({a*10.73f,147.5+j*3.31,.13},X*5.53,Y*.114,white);
  for(int j=0;j<4;j++){
   V q(17.53*a,149.78+j*7.1,.1);
   plazaLamp(m,q);
  }
  hedge(out,{a*14.98,164,.693},{1.3,32.6,1.27},0x495a1d,0,.62);
  hedge(out,{a*39.65,147,.66},{38.16,1.51,1.238},0x445d22,0,.58);
 }
}
int main(){
 Pack p("gate");Parts out(p);
 forecourt(out);plaque(out);oldSquare(out);south(out);
}
