#include "architecture.hpp"
u32 cladding=M(PANEL,0xf2f2ec),alum=M(METAL,0xbfc6c3),grille=M(GRATE,0x818583),rim=M(PLASTER,0xf6f5ee),slate=M(PANEL,0x8c9493),greenglass=M(GLASSGREEN,0x174d48),blueglass=M(GLASSBLUE,0x1e4148),stone=M(92,0xb6b8b2),iron=M(METAL,0x495152);
void plant(Trio&t,V p,V ax,V ay,int n){
 for(int i=0;i<n;i++){
  V a=p+ax*(i*2.52f);
  t.m.obox(a+Z*.55,ax*2.22,ay*1.77,Z*1.15,cladding);
  t.m.obox(a+Z*1.105,ax*2.,ay*1.56,Z*.113,grille);
  for(int s:{-1,1}){
   V q=a+ax*(s*.467)+Z*1.159;
   t.d.pole(q,.065,.431,iron,9);
   t.d.ring(q+Z*.075,X,Y,.39,.031,frg,10,5);
   t.d.pole(q,.11,.086,frg,7);
   for(int k=0;k<8;k++)t.d.beam(q+Z*.092,q+polar(tau*k/8,.411,.092),.027,.023,frg);
  }
  t.d.obox(a-ay*.898+Z*.55,ax*1.852,ay*.067,Z*.92,grille);
 }
}
void story(Parts&out,Shape&g,int code){
 bool optical=code>=20;
 int i=optical?code-20:code;
 int maxF=optical?7:8;
 float dz=optical?4.514f:4.396f,z=dz*i,top=z+dz;
 if(code==9)z=11.46f,top=16.319f;
 if(i==maxF)top=z+1.25;
 Trio t(out,g.mid+Z*z,784,220);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 g.floor(b,top,i>=maxF?stone:cladding);
 if(i==0||i==2||i==3||code==9)g.floor(b,z+.005,slate);
 g.edges([&](V a,V v,int ring){
  float w=len(v-a);if(w<.014)return;
  V ax=unit(v-a),r=cross(ax,Z),o=(a+v)*.5;
  float mid=(top+z)*.5f;
  bool endface=w<6.f||(fabsf(ax.y)>.94&&a.x>1620&&i<3);
  auto level=[&](Mesh&m,float a,float b,float push,float deep,u32 color){
   m.obox(o+Z*(a+b)*.5+r*push,ax*(w+.026f),-r*deep,Z*(b-a),color);
  };
  if(i==maxF){
   b.quad(a+Z*z,v+Z*z,v+Z*top,a+Z*top,cladding);
   m.beam(a+Z*top,v+Z*top,.288,.17,rim);
   if(optical&&w>12&&rn()<.67){
    V start=a+ax*2-r*1.335+Z*top;
    plant(t,start,ax,-r,min(7,int(w/2.5)-2));
   }
   return;
  }
  bool white=optical?endface:(w<2.73f || (i<2&&a.y>447&&w<4.95));
  u32 tint=white?cladding:optical?shade(greenglass,rr(.81,1.176)):shade(blueglass,rr(.81,1.085));
  b.quad(a+Z*z,v+Z*z,v+Z*top,a+Z*top,tint);
  if(w<.71f)return;
  int panels=max(1,int(roundf(w/(optical?1.26f:1.55f))));
  float sp=w/panels;
  if(!optical){
   bool topband=i>=4||code==9;
   auto ivory=white?rim:cladding;
   level(b,top-1.076,top+.028,.09,.361,ivory);
   level(m,top-1.199,top-1.045,.222,.244,white?alum:iron);
   level(m,top-.258,top-.145,.251,.134,alum);
   level(b,z,z+.551,.114,.322,ivory);
   level(m,z+.539,z+.704,.209,.22,alum);
   level(m,z+2.444,z+2.522,.022,.21,white?alum:frg);
   if(topband){
    level(b,top-.16,top+.147,.295,.913,rim);
    level(m,top+.013,top+.126,.721,.071,slate);
   }else if(i==2||i==3){
    level(m,top-.521,top-.414,.289,.143,slate);
   }
  }else{
   level(b,top-1.243,top+.015,.116,.451,cladding);
   level(b,z,z+.883,.115,.44,cladding);
   level(m,top-1.38,top-1.275,.194,.225,alum);
   bool fins=(o.x<1925&&o.y>113||o.y>195||o.x<1960&&o.y<70||fabsf(ax.y)>.805f);
   float portal=o.x<1918&&o.y>119&&o.y<204?1:0;
   if(fins)for(int j=0;j<panels;j++){
    float u=(j+.5)/panels;
    bool keep=!(i==4&&(u<.36||u>.78)||i==3&&u>.33&&u<.4||i==2&&u>.4&&u<.49);
    if(!keep)continue;
    V pos=a+ax*sp*j+r*.391;
    b.obox(pos+Z*mid,ax*.633,-r*.413,Z*dz,rim);
    m.obox(pos+Z*mid+r*.209,ax*.104,-r*.127,Z*dz,alum);
    if(portal)d.obox(pos+Z*mid+ax*.355,ax*.021,-r*.579,Z*dz,slate);
   }
   if(!fins)level(m,z+1.137,z+1.198,.011,.183,frg);
  }
  for(int j=0;j<panels;j++){
   V pos=a+ax*(sp*j);
   m.obox(pos+Z*mid+r*.036,ax*.064,-r*.168,Z*dz,white?M(PAINT,0xc7cbc9):iron);
   if(white)continue;
   if(rn()<.14){
    float v1=rr(.21,1.69);
    d.rect(pos+ax*sp*.5+Z*(top-1.345-v1*.5)+r*.024,ax*(sp-.133),Z*v1,M(PANEL,choose({0x5f6b6d,0x748687,0x445354,0x858f91})));
   }
   if(j%4==0&&rn()<.39)d.obox(pos+ax*sp*.5+Z*(z+1.861)+r*.064,ax*(sp-.138),-r*.044,Z*2.17,shade(tint,.55));
  }
  if(i==maxF-1){
   b.beam(a+Z*(top+.33),v+Z*(top+.33),.312,.78,cladding);
   m.beam(a+Z*(top+.755),v+Z*(top+.755),.38,.111,alum);
  }
 });
}
#include "labterraces.hpp"
void linkandlawn(Parts&out){
 terraces(out);
 Trio c(out,{1541,423,13},641,230);
 auto&b=c.b;auto&m=c.m;
 vector<V> edge={{1459,421},{1450,461},{1469,469},{1534.87,473.37},{1554,476.62},{1619.15,511.52},{1632,504},{1638,494}};
 for(int j:{1,2,4,6,7}){
   b.beam(edge[j-1]+Z*.128,edge[j]+Z*.128,3.61,.16,M(ASPH,0x47484b));
 }
 b.beam({1544,474.64,.138},{1555,419,.138},6.01,.18,M(ASPH,0x45454a));
 V start(1547.04,454.34,.103),end(1564.7,375.16,.103),axis=unit(end-start),across=axis.perp();
 b.obox((start+end)*.5,axis*len(end-start),across*20.42,Z*.161,M(ASPH,0x434545));
 for(int k:{-1,1}){
  V s=start+across*(k*9.35)+Z*.093,v=end+across*(k*9.35)+Z*.093;
  m.beam(s,v,.183,.031,M(PAINT,0xf1ba4a));
  for(float u:{.0f,.58f}){
   V g=mixv(s,v,u);m.beam(g,g+axis*25.98-across*(18.7*k),.18,.026,M(PAINT,0xe9ae47));
   m.beam(g,g-across*(18.7*k),.18,.026,M(PAINT,0xe9ae47));
   m.beam(g+axis*25.98,g+axis*25.98-across*(18.7*k),.18,.026,M(PAINT,0xe9ae47));
  }
 }
 for(auto [x,y,j]:vector<tuple<float,float,int>>{{1471,451,1},{1529,453,1},{1566,463,1},{1618,483,1},{1658,372,0},{1580,393,0}}){
  b.block(x,y,0,2.4,2.74,9.,cladding);m.block(x,y,-.012,3.54,4.35,.49,slate);
 }
 Trio t(out,{1957,121,13},846,243);
 auto&bb=t.b;auto&mm=t.m;
 for(int k:{-1,1}){
  V p={1964,95+14*k};
  bb.pole(p,15.77,.929,cladding);bb.tube(p,p+Z*15.77+X*6.28,.439,rim,9);
  bb.pole({1919,156.f+20.02f*k,0},15,1.62,cladding,9);
 }
 bb.block(1979,96,12.84,33,38,.68,alum);
 mm.rect({1979,96,13.24},X*32,Y*36,greenglass);
 mm.rect({1962.31,96,13.02},-Y*36,Z*.75,iron);
 lettering(mm,"wnlo",{1961.68,96,14.55},30.84,2.461,.218,M(PAINT,0x1f53a2),-Y,Z);
 for(int j=-7;j<=7;j++){
  mm.beam({1964,96+j*2.42,13.375},{1994,96+j*2.42,13.375},.129,.131,alum);
  mm.pole({1962,96+j*2.1,13.01},1.42,.046,frg,7);
 }
 for(int i=0;i<19;i++)mm.beam({1964+i*1.58,78,13.37},{1964+i*1.58,114,13.37},.093,.138,alum);
 bb.rect({1947,95,.039},X*108,Y*74,M(GRASS,0x778931));
 for(int s:{-1,1}){
  V a={1899,92.f+20*s,.094},g={1981,96+11*s,.094};
  bb.beam(a,g,7.3,.093,M(ASPH,0x535553));
  mm.beam(a+Z*.049,g+Z*.049,.121,.015,M(PAINT,0xe4ddbb));
  for(float y:{134.f,180.f})mm.block(1917+s*4,y,0,3.6,5.91,13.58,cladding);
 }
 for(int j=0;j<8;j++){
  V p={1979,89+2*j,.107};
  mm.rect(p,X*6.92,Y*1.18,M(PAINT,0xf4edef));
 }
 for(int j=0;j<8;j++){
  V p={1969,65,13.5};p.y-=2.4*j;
  mm.beam(p,p+X*24+Y*8,2.32,1.09,M(GLASSBLUE,0x5d8196));
 }
}
int main(){
 Pack pack("labs");Parts out(pack);int k;ifstream in("labs.txt");
 while(in>>k){Shape g;g.read(in);story(out,g,k);}
 linkandlawn(out);
}
