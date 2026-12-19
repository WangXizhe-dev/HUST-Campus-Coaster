#include "park.hpp"
// Guanshan / Luoyu Road. Geometry is in the same undistorted metres as the ride.
map<string,vector<V>> paths;
u32 ink=M(METAL,0x283036),dark=M(PAINT,0x31383c),cold=M(STEEL,0x989e9d),cer=M(PAINT,0xe8e9e5),navy=M(PAINT,0x1d385a),ochre=M(PAINT,0xdba74b),pink=M(PAINT,0xa8497d);
void pavement(Parts&out){
 ifstream f("pavement.dat");int mat;u32 c;float z;
 while(f>>mat>>c>>z){
  Shape g;g.read(f);Mesh&m=out.at(g.mid,mat==68?636:3200,NOCAST,0,70);
  g.floor(m,z,M(mat,c));
 }
 // The road paint is read facing west.
 Mesh&m=out.at({26,-52},289,NOCAST);
 for(int j=0;j<4;j++)lettering(m,"borrow"+to_string(j),{50.92f-3.18f*j,-53.061,.097},1.649,2.318,.004,cer,Y,-X);
 // highway traffic islands
 for(auto p:vector<vector<V>>{{{30,-64},{43,-64},{32,-71},{26,-73},{23,-70}},{{12,-75},{18,-77},{13,-86}},{{-53,-66},{-40,-66},{-32,-70},{-35,-74}},{{-20,-79},{-15,-79},{-13.47,-87}}}){
  for(int i=0;i<p.size();i++){
   V a=p[i],b=p[(i+1)%p.size()];
   auto&g=out.at(a,352);
   g.beam(a+Z*.15,b+Z*.15,.162,.179,rock);
  }
 }
 ifstream dat("streets.dat");string name;int n;
 while(dat>>name>>n){auto&v=paths[name];v.resize(n);for(auto &p:v)dat>>p.x>>p.y;}
}
void traffic(Parts&out,V origin,float angle,float len,float h,int light){
 Trio t(out,origin,411,135);t.set(Transform(origin,angle));
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 b.frustum(O,Z*(h+.414),.156,.087,cold,11);
 m.pole(O,1.045,.21,dark,12);
 m.pole(Z*1.016,.124,.212,ochre,11);
 m.tube(Z*h,V(len,0,h-.116),.081,cold,10);
 m.beam(Z*(h-.831),V(len*.245,0,h-.031),.072,.071,cold);
 for(int k=0;k<2;k++){
  float x=len*(k?.52f:.92f);
  V pos(x,-.179,h-.068);
  b.box(pos,{1.485,.346,.612},ink);
  for(int r=0;r<3;r++){
   V c=pos+V((r-1)*.452,-.179,0);
   int index=k?0:light;
   u32 col=index==r?M(LAMP,r==0?0xff170b:r==1?0xf9b724:0x00ff92):M(GLASSGREY,0x151918);
   m.tube(c,c-Y*.061,.173,col,14,2);
   d.ring(c-Y*.067,X,Z,.177,.021,dark,16,5);
   for(int j=0;j<10;j++){
    V p=c+polar(j*PI/10,.193).x*X+sinf(j*PI/10)*Z*.193;
    V q=c+polar((j+1)*PI/10,.193).x*X+sinf((j+1)*PI/10)*Z*.193;
    d.quad(p,q,q-Y*.193,p-Y*.193,dark);
   }
  }
 }
 m.box(V(.18,-.203,2.37),{.407,.231,.819},ink);
 m.tube(V(.18,-.322,2.518),V(.18,-.337,2.518),.122,M(LAMP,0xe63122),13);
 m.tube(V(.18,-.322,2.22),V(.18,-.337,2.22),.122,M(GLASSGREY,0x112524),13);
 for(int j=1;j<4;j++){
  float x=len*.245*j;
  V v(x,0,h+.31);
  d.box(v-Z*.2,{.187,.199,.256},cer);
  m.box(v,{.236,.379,.135},cer);
  d.box(v+Y*.19,{.211,.033,.092},dark);
 }
 t.reset();
}
void laneFence(Parts&out,V a,V b,int level=0){
 V u=unit(b-a);float l=dist(a,b);
 if(l<.1)return;
 int n=max(1,int(ceilf(l/2.934)));
 auto&m=out.at(a,430);auto&d=out.at(a,167);
 u32 col=level?dark:M(PAINT,0xe8e4db);
 float h=level?1.146:.834;
 for(int j=0;j<=n;j++){
  V p=mixv(a,b,float(j)/n);
  m.box(p+Z*h*.5,{.081,.081,h},col);
  m.box(p+Z*.081,{.211,.304,.146},M(PAINT,0x414453));
  if(level)m.orb(p+Z*h,{.068,.068,.09},cold,7,4);
  if(j<n){
   for(int q=0;q<15;q++){
    V f=p+u*((q+.48)*l/n/15);
    d.box(f+Z*(h*.5+.046),{.023,.023,h-.178},col);
    if(q%3==1&&!level)d.box(f+Z*(h*.5+.066),{.031,.031,.463},M(PAINT,0x44728c));
   }
  }
 }
 for(float z:{.16f,h-.033f})m.beam(a+Z*z,b+Z*z,.062,.063,col);
}
void guide(Parts&out){
 traffic(out,{26.71,-37.153},PI*.5f,-10.463,6.179,2);
 traffic(out,{-26.583,-65.051},-PI*.5f,-9.432,6.18,2);
 traffic(out,{12.98,-75.671},PI,9.641,6.173,0);
 traffic(out,{-13.842,-77.48},0,7.16,6.18,0);
 for(string street:{"main","south"}){
  auto&v=paths.at(street);bool main=street=="main";
  float next=15;
  for(int j=1;j<v.size();j++){
   V a=v[j-1],b=v[j],r=unit(b-a).perp(),c=(a+b)*.5;
   if((main?abs(c.x):abs(c.y))>(main?67:113)){
    laneFence(out,a+Z*.068,b+Z*.068);
    for(float side:{1.f,-1.f}){
     V off=r*side*(main?16.121f:12.247f);
     auto&m=out.at(a,624);
     kerb(m,a+off+Z*.061,b+off+Z*.061,.186,.154,rock);
    }
   }
   next-=dist(a,b);
   if(next<0){
    next+=34.996f;
    for(int k:{-1,1}){
     if(main&&(abs(a.x)<35||abs(a.x-87)<9||abs(a.x+141)<25||abs(a.x-193)<21))continue;
     if(!main&&a.y> -126)continue;
     V base=c+r*k*(main?16.934:13.615)+Z*.079;
     if(distRoute(base+Z*7)<6.5)continue;
     Mesh &m=out.at(base,542);
     lamp(m,base,-r*k,10.787);
     m.pole(base,1.673,.106,M(PAINT,0x383f40),10);
     for(int j=0;j<4;j++)m.pole(base+Z*(j*.372+.109),.141,.11,ochre,9);
    }
   }
  }
 }
 // Fence along the sidewalk of the south entrance. Gaps for the two guardhouses and the subway stairs.
 for(auto span:vector<pair<float,float>>{{-413,-281},{-276,-171},{-168,-39},{39,78},{97,229},{253,321}}){
  for(float x=span.first;x<span.second;x+=3.89f){
   float q=min(span.second,x+3.89f);auto foot=[](float x){return V(x,-17.07+min(0.f,x+245)*.227f,.06);};
   V a=foot(x),b=foot(q);if(distRoute(a,24)<2.4)continue;
   Mesh&m=out.at(a,385);
   m.beam(a+Z*.273,b+Z*.273,.295,.519,M(TILE,0xb6ada1));
   m.beam(a+Z*.56,b+Z*.56,.375,.082,pearl);
   m.box(a+Z*1.026,{.419,.463,2.134},rock);
   m.box(a+Z*2.049,{.565,.558,.134},pearl);
   m.box(a+Z*2.147,{.417,.452,.085},rock);
   for(float z:{.741f,1.68f,1.91f})m.beam(a+Z*z,b+Z*z,.057,.051,dark);
   auto&d=out.at(a,191);
   for(int j=1;j<24;j++){
    V p=mixv(a,b,j/24.f);
    d.box(p+Z*1.19,{.028,.026,1.355},dark);
    if(j%3==0)d.frustum(p+Z*1.85,p+Z*1.96,.058,.005,dark,6);
   }
  }
 }
}
// Street-facing transfer canopy
void tubeStation(Parts&out,V p,float ang,string code){
 Trio t(out,p,466,121);t.set(Transform(p,ang));auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 g=M(GLASSGREY,0x394c51);
 b.block(0,5.759,.106,7.374,11.561,3.252,g);
 b.block(0,5.737,3.223,7.941,12.415,.288,M(TILE,0xb6ada1));
 b.block(0,5.697,3.497,8.094,12.736,.141,cer);
 m.block(0,5.674,3.626,7.752,12.438,.059,frg);
 m.block(0,5.693,3.67,5.245,9.897,.063,g);
 for(int i=-2;i<=2;i++)m.box({i*1.096,5.68,3.736},{.047,10.144,.081},frg);
 for(int s:{-1,1}){
  b.block(s*3.526,5.657,.03,.517,12.112,.63,M(TILE,0xb6ada1));
  for(int j=0;j<=6;j++)m.block(3.671*s,j*1.898,.05,.168,.149,3.263,ink);
  m.block(3.688*s,5.692,.774,.138,11.67,.061,frb);
  m.block(3.688*s,5.692,2.551,.138,11.67,.111,frb);
  m.block(3.596*s,-.129,.128,.368,.468,3.069,ink);
  m.block(3.596*s,-.129,1.938,.419,.525,.182,pink);
  lettering(d,code,{3.596f*s,-.377,2.77},.215,.255,.017,cer);
 }
 m.block(0,-.229,2.647,7.078,.209,.611,navy);
 m.block(0,-.238,2.587,7.177,.211,.077,cer);
 m.block(2.493,-.337,2.844,.425,.029,.205,pink);
 lettering(m,"wstation",{0,-.354,2.999},1.983,.245,.034,cer);
 lettering(d,"stationEN",{0,-.363,2.797},1.932,.066,.018,cer);
 lettering(m,"wuM",{-2.449,-.353,2.946},.93,.193,.03,cer);
 lettering(d,"wm2",{2.493,-.374,2.946},.354,.109,.018,cer);
 lettering(m,"wm",{-3.153,-.348,2.94},.285,.271,.04,cer);
 lettering(m,code,{2.959,-.358,2.965},.235,.255,.039,cer);
 // entrance sign pole and wayfinder
 b.pole({4.35,-.43,.08},5.642,.091,frb,9);
 m.block(4.35,-.43,3.677,.322,.315,1.557,navy);
 m.block(4.35,-.43,5.16,.548,.571,.675,ink);
 lettering(m,"wm",{4.35,-.739,5.503},.412,.421,.036,cer);
 lettering(m,"wm",{4.642,-.43,5.503},.412,.421,.036,cer,Y,Z);
 m.rect({0,-.306,1.26},X*6.732,Z*2.399,M(GLASSGREY,0x192126));
 for(int j=0;j<3;j++)m.block(-2.085+j*2.051,-.416,0,.193,.621,1.036,frg);
 t.reset();
}
void stops(Parts&out){
 auto&v=paths.at("tram");
 for(int j=0;j+1<v.size();j++){
  V p=v[j],q=v[j+1];
  auto tangent=[&](int k){return unit(v[min(int(v.size())-1,k+1)]-v[max(0,k-1)]).perp();};
  V lp=tangent(j),lq=tangent(j+1);
  Mesh&m=out.at(p,670);
  for(int s:{-1,1}){
   for(float d:{-.71f,.71f}){
    V a=p+lp*(s*1.635+d),b=q+lq*(s*1.635+d);
    m.beam(a+Z*.096,b+Z*.096,.151,.061,M(DARKIRON,0x40403c));
    m.beam(a+Z*.129,b+Z*.129,.069,.01,M(STEEL,0xcbc6bf));
   }
  }
 }
 for(V p:vector<V>{{-152,-71.64},{-135,-33.42},{-175,-66.17},{190,-70.6}}){
  bool rail=abs(p.x+152)<.1;
  float len=rail?39.87f:18.78f,deep=rail?4.86f:2.27f;
  int n=rail?8:4;
  float h=rail?.439f:.163f;
  Trio t(out,p);t.set(Transform(p,p.y< -61&&!rail?PI:0));
  auto&m=t.m;auto&b=t.b;auto&d=t.d;
  b.block(0,0,0,len,deep,h,rock);
  b.block(0,0,h+2.931,len,deep,.193,M(METAL,0x898b8b));
  m.block(0,0,h+3.122,len+.168,deep+.109,.098,frg);
  for(int j=0;j<=n;j++){
   float x=(j/(float)n-.5f)*(len-.772f);
   m.block(x,.492,h,.172,.209,2.955,frg);
   m.beam({x,.532,h+2.11f},{x,-deep*.403,h+2.943f},.093,.12,frg);
   if(j==n)continue;
   m.block(x+2.209,.53,h+.237,3.678,.102,2.073,M(GLASSBLUE,0x5a767d));
   m.block(x+2.201,.462,h+.345,3.36,.033,1.847,M(PAINT,choose({0x3f6668,0x5c7897,0x40526e,0x7a3c27})));
   for(int s:{-1,1})m.block(x+2.206+s*.966,.17,h,.103,.379,.431,frg);
   m.block(x+2.206,.137,h+.394,2.629,.45,.112,cold);
  }
  m.block(0,-deep*.5,h+2.481,len,.138,.506,navy);
  lettering(m,rail?"tramname":"busstop",{0,-deep*.5f-.084,h+2.719},rail?1.078:2.154,.302,.037,cer);
  if(rail)lettering(m,"optics",{-8.49,-deep*.5f-.091,h+2.695},1.941,.305,.036,cer);
  t.reset();
 }
}
int main(){
 Pack p("street");Parts out(p);pavement(out);guide(out);stops(out);
 tubeStation(out,{85.841,-26.113},PI*.5,"D");
 tubeStation(out,{249.24,-29.021},PI*.5,"C");
 tubeStation(out,{176.46,-86.231},-PI*.5,"B");
 tubeStation(out,{110.08,-85.412},PI*.5,"A3");
 tubeStation(out,{40.862,-121.261},PI,"A2");
 tubeStation(out,{-36.815,-121.262},PI,"A1");
}
