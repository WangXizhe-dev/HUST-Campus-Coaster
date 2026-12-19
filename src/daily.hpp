#pragma once
#include "geometry.hpp"
namespace Daily {
const u32 bone=M(CLOTH,0xf2eae1),flax=M(CLOTH,0xcfb693),graph=M(CLOTH,0x232429),seam=M(CLOTH,0x39393f);
const u32 sidewall=M(LEATHER,0x272a2e),tyre=M(LEATHER,0x353437),frame=M(METAL,0x262729),bright=M(STEEL,0xc0c5ca);
u32 bikeColor(int type){return M(ENAMEL,type==0?0xf4b921:type==1?0x308bc3:type==2?0x43b0b4:type==3?0xe49728:type==4?0x353942:0x9a2930);}
void bicycle(Mesh&m,int type,bool hi,bool parked){
 u32 c=bikeColor(type),cream=M(PAINT,0xf1ead9),col=type==1?cream:c;
 bool share=type<=3;
 int N=hi?24:12;
 const V crank(0,.019,.302),post(0,-.158,.904),upper(0,.337,.918),down(0,.433,.574),bars(0,.295,1.029);
 for(int s:{1,-1}){
  V hub(0,s*.54,.34);
  m.fx=fxcode(s>0?29:30);
  m.tube(hub-X*.092,hub+X*.092,.054,frame,6);
  m.ring(hub,Y,Z,.311,.029,sidewall,N,hi?6:4);
  m.ring(hub,Y,Z,.284,.016,share?c:bright,N,4);
  if(hi){
   for(int i=0;i<20;i++){
    V p=hub+Y*(.289*cosf(i*tau/20))+Z*(.289*sinf(i*tau/20));
    m.tube(hub+X*(i%2==0?.047:-.047),p,.0033,bright,3,0);
    if(!(i%10))m.box(mixv(hub,p,.75),{.022,.046,.079},M(PAINT,0xe9b43b));
   }
  }
  m.fx=0;
  if(share){
   m.ring(hub,Y,Z,.357,.024,sidewall,N/2,4,s==1?.41f:0.f,2.71f);
   if(s<0){
    m.box(hub+V(0,-.096,.361),{.107,.273,.064},col);
    m.box(hub+V(0,-.353,.18),{.047,.034,.091},M(PAINT,0xc3180b));
   }
  }
  for(int k:{1,-1}){
   V a=hub+X*(.065*k);
   if(s>0)m.tube(a,down,.024,c,6);
   else{
    m.tube(a,post-Z*.237,.018,col,5);
    m.tube(a,crank+X*.067*k,.019,col,5);
   }
  }
 }
 m.tube(crank,post,.026,frame,7);
 m.tube(crank,post-Z*.189,.036,c,6);
 m.tube(crank,down+Z*.067,.048,col,7);
 m.tube(down,upper,.033,c,7);
 m.tube(upper,bars,.02,bright,6);
 if(!share)m.tube(upper-Z*.062,post-Z*.201,.027,c,6);
 if(hi){
  m.tube(crank+X*.048,crank+X*.086,.104,frame,10);
  m.beam(crank+X*.081,V(.081,-.55,.34),.031,.127,frame);
  m.beam(crank+X*.094+Z*.056,V(.094,-.55,.392),.017,.054,c);
  m.box({0,-.32,.685},{.116,.084,.154},sidewall);
  m.fx=fxcode(32);
  for(int s:{1,-1}){
   V a=crank+X*s*.09,q=a+Y*s*.151;
   m.beam(a,q,.022,.019,bright);
   m.tube(q,q+X*s*.091,.021,sidewall,5);
  }
  m.fx=0;
 }
 m.orb(post,{.108,.184,.048},sidewall,hi?11:6,4);
 m.tube(bars-X*.194,bars+X*.194,.017,frame,7);
 for(int s:{-1,1}){
  m.tube(bars+X*.117*s,bars+V(s*.276,-.057,.036),.023,sidewall,5);
  if(hi){
   m.tube(bars+X*.152*s,bars+V(s*.253,.017,.003),.008,bright,4);
   m.curve({bars+X*.118*s,bars+V(s*.154,.127,-.158),down},.005,sidewall,4);
  }
 }
 if(share){
  V basket(0,.549,.769);
  m.tube(upper,basket,.02,frame,6);
  m.box(basket,{.326,.261,.027},sidewall);
  for(int j=0;j<4;j++){
   V a=basket+Z*.171,u=j%2?X:Y,v=j%2?Y:X;
   int s=j>1?1:-1;
   V x0=u*(j%2?.179:.152),v0=v*(j%2?.152:.179)*s;
   m.beam(a-x0+v0,a+x0+v0,.019,.021,frame);
   for(int k=0;k<=(hi?6:1);k++){
    V off=v0+x0*(2*k/(hi?6.f:1.f)-1);
    m.tube(basket+off*.867,a+off,.007,frame,4);
   }
   if(hi)m.beam(a-.081*Z+(-x0+v0)*.943,a-.081*Z+(x0+v0)*.943,.009,.011,sidewall);
  }
  m.box(basket+Y*.149+Z*.094,{.151,.012,.102},c);
 }
 if(parked)m.tube({0,-.235,.319},{-.212,-.372,.012},.017,frame,5);
}
struct Student{
 int style;bool run,ride,idle,hi,woman,sport,phone,hood;
 u32 coat,jeans,skin,shoe,hair,bag,trim;
 float b;
 Student(int type,int id,bool quality):style(id),run(type==2),ride(type==3),idle(type==1),hi(quality){
  sr=0x46613+id*1310389+type*11;
  woman=(id%2);sport=run||type==5;
  phone=idle&&id%3==1;hood=!sport&&id%3==0;b=woman?.928f:1.f;
  coat=M(CLOTH,choose({0xd7cabc,0x42566c,0x26262a,0xf2ede6,0xede5d8,0x363331,0x726c59,0x404e5d,0x86624a,0xb2bab7,0x363731,0xc3aa8b,0x96a5ae}));
  if(id%6==3)coat=M(CLOTH,woman?0x993735:0x285781);
  if(id%8==1)coat=M(CLOTH,woman?0xe5b5aa:0x2a302d);
  if(sport)coat=M(CLOTH,choose({0x25384d,0x126ba6,0x9a333b,0xe0a239,0x212e37,0xe4e7e9,0xf0ede3}));
  if(run&&id>=10)coat=M(CLOTH,id%2==0?0xb5252c:0x266c9d);
  jeans=M(CLOTH,choose({0x263042,0x2c2e33,0x494f59,0x272426,0x485773,0x617890,0x3c3b46,0x32302e}));
  skin=M(SKIN,choose({0xe8b18e,0xe6b997,0xe1a17f,0xf1bea1,0xcc8765,0xd59872}));
  if(woman)skin=blend(skin,0xf0c6ad,.31);
  hair=M(CLOTH,choose({0x171411,0x201814,0x1f1614,0x171418,0x392720}));
  shoe=M(LEATHER,choose({0xf5efe4,0xe8e7de,0xeee8df,0x302d2f,0x354155,0x837160}));
  bag=M(CLOTH,choose({0x242221,0x483a2f,0x272732,0x242738,0x2b2922,0xbbac92,0x655544,0x483643,0x463d4a,0x293140}));
  trim=blend(coat,graph,.21);
 }
 void limb(Mesh&m,V a,V q,float w,float r,u32 col){
  V d=unit(q-a);int n=hi?8:5;
  m.frustum(a-d*.009,q+d*.009,w,r,col,n,3);
  if(hi)m.orb(q,{r,r,r*.83},col,8,5);
 }
 void legs(Mesh&m){
  for(int side:{-1,1}){
   int s=side>0?0:1;float x=.092*side*(ride?1.26:1);
   V hip(x,0,.934),knee(x,0,.504),ankle(x,0,.093);
   if(idle){
    knee+=V(side*.024,.045*side,.001);
    ankle+=V(side*.057,.109*side,0);
   }
   m.fx=fxcode(21+s);
   limb(m,hip,knee,.101*b,.072*b,jeans);
   if(hi)m.orb(hip,{.092,.096,.092},jeans,9,5);
   m.fx=fxcode(23+s);
   limb(m,knee,ankle+Z*.035,.074*b,.056*b,jeans);
   if(hi){
    m.tube(ankle+Z*.014,ankle+Z*.087,.057,shade(jeans,.891),8);
    if(run||style%5==0)m.beam(knee+X*.069*side,ankle+V(.049*side,0,.061),.014,.013,shade(jeans,1.67));
   }
   m.fx=fxcode(25+s);
   V sole=ankle+V(0,.059,-.064);
   m.orb(sole,{.062*b,.138,.028},bone,hi?10:6,4);
   m.orb(sole+Z*.031,{.062*b,.133,.049},shoe,hi?10:6,4);
   if(hi){
    m.orb(ankle,{.059*b,.074,.059},shoe,9,5);
    for(int j=0;j<3;j++)m.tube(sole+V(-.058,j*.019,.072-.01*j),sole+V(.058,j*.019,.072-.01*j),.005,bone,4);
    m.box(sole-Y*.124+Z*.027,{.077,.012,.028},trim);
   }
  }
  m.fx=0;
 }
 void head(Mesh&m){
  float yaw=((style%7)-3)*.086+((idle&&!phone)?(style%2?.23:-.23):0);
  float pitch=phone?-.36f:ride?.111f:(style%5)*.036f-.09f;
  Transform orig=m.t;
  V L=polar(yaw),F=L.perp();V U=Z*cosf(pitch)-F*sinf(pitch);
  Transform ht(V(0,.036,1.592),L,cross(U,L),U);m.set(orig.then(ht));
  m.orb({0,.002,.029},{.094*b,.112,.129},skin,hi?12:7,hi?8:5);
  m.orb({0,-.019,.078},{.103*b,.119,.115},hair,hi?12:7,hi?8:5);
  m.orb({0,-.055,.029},{.099*b,.078,.121},hair,hi?10:7,hi?6:5);
  if(woman&&style%3!=2){
   if(ride||run||style%5==1){
    m.orb({0,-.135,.084},{.061,.059,.054},hair,8,5);
    m.oval({0,-.133,.116},{0,-.188,-.151},.044,.043,hair,9,6);
    m.tube({-.045,-.137,.085},{.045,-.137,.085},.012,coat,7);
   }else{
    m.orb({0,-.067,-.048},{.111,.094,.183},hair,hi?10:6,6);
    for(int s:{-1,1})m.oval({.083f*s,0,.06},{.106f*s,.057,-.193},.04,.046,hair,8,5);
   }
  }
  if(style%7==2||run&&style%5==0){
   m.orb({0,-.013,.118},{.11,.127,.08},style%3?graph:bone,10,6);
   m.orb({0,.119,.109},{.087,.104,.011},style%3?graph:bone,9,4);
  }
  if(hi){
   if(style%5!=0)for(int j=-3;j<4;j++){
    float u=j*.023f;
    m.oval({u-.02f,.059f-u*u*3,.141f},{u+.018f,.103f-u*u*2.86f,.079f+.009f*cosf(5*j+.7f*style)},.024f,.011f,hair,7,4);
   }
   m.orb({0,.104,.016},{.016,.021,.023},shade(skin,.978),9,6);
   m.oval({-.024,.104,-.019},{.024,.104,-.019},.004,.003,M(SKIN,0x9e5c4e),6,4,Y);
   for(int s:{-1,1}){
    m.orb({.09*s,.002,.016},{.016,.026,.031},skin,7,4);
    m.orb({.033*s,.107,.041},{.012,.004,.0054},hair,8,5);
    m.oval({.015*s,.107,.059},{.061*s,.09,.058},.003,.004,hair,6,4,Y);
    if(style%4==1){
     m.ring({.041*s,.114,.041},X,Z,.028,.0037,frame,12,3);
     m.tube({.068*s,.112,.041},{.097*s,.006,.044},.004,frame,4);
     m.tube({0,.115,.04},{.016*s,.115,.042},.003,frame,4);
    }
    if(style%7==1)m.orb({.099*s,.021,.016},{.01,.012,.017},bone,7,4);
   }
  }
  m.set(orig);
 }
 void torso(Mesh&m){
  int N=hi?14:8;
  const float rings[9][4]={{.868,.211,.164,.005},{.911,.209,.155,.001},{.946,.202,.146,-.003},{1.079,.179,.121,0},{1.208,.177,.125,0},{1.344,.193,.125,0},{1.412,.201,.109,0},{1.457,.162,.087,0},{1.487,.072,.074,.007}};
  u32 first=m.v.size();
  float sh=hood?1.075f:1.f;
  for(int j=0;j<9;j++){
   auto l=rings[j];
   for(int k=0;k<=N;k++){
    float a=tau*k/N;V n=polar(a,1,j>=7?.6:j==0?-.31:0);
    float r=j>2&&j<6?.0051f*sinf(6*a+j):0;
    float radius=l[1]*b*sh+r;
    V p(cosf(a)*radius,l[3]+sinf(a)*(sh*l[2]+r),l[0]);
    u32 tint=j<2?trim:coat;
    u32 h=m.vert(p,unit(n),tint,p.x,p.z,.84+.16*sinf(j*.344));
    if(j&&k)m.qidx(h-N-2,h-N-1,h,h-1);
   }
  }
  m.tube({0,.006,1.439},{0,.029,1.568},.062*b,skin,8);
  m.orb({0,.003,1.462},{.113,.089,.046},shade(coat,.81),10,5);
  if(hood)m.orb({0,-.093,1.434},{.183,.111,.087},trim,9,6);
  if(hi){
   if(style%3!=1){
    m.curve({{0,.138,.912},{0,.134,1.174},{0,.142,1.321},{0,.104,1.437}},.0057,shade(trim,.65),5);
    m.box({0,.139,1.367},{.009,.01,.046},bright);
   }
   if(hood)for(int s:{1,-1}){
    m.tube({s*.084,.044,1.473},{s*.048,.134,1.265},.0045,flax,4);
   }
   if(style%4==0)m.box({.099,.12,1.339},{.048,.008,.034},bone);
   for(int s:{1,-1}){
    m.tube({s*.096,.114,1.08},{s*.144,.09,.991},.008,trim,4);
   }
  }
  head(m);
  if(!run&&style%5!=2){
   m.orb({0,-.169,1.162},{.169,.104,.24},bag,hi?11:7,7);
   m.orb({0,-.197,1.073},{.173,.097,.158},shade(bag,.942f),hi?10:6,6);
   if(hi){
    for(int s:{-1,1}){
     m.curve({{s*.098,-.145,1.293},{s*.143,-.106,1.434},{s*.134,0,1.478},{s*.137,.106,1.38},{s*.157,.112,1.247},{s*.182,-.02,1.14},{s*.113,-.152,1.052}},.025,bag,6);
     m.tube({s*.155,.107,1.234},{s*.165,.085,1.15},.01,seam,5);
     m.curve({{0,-.285,1.144},{s*.085,-.269,1.139},{s*.153,-.228,1.094}},.007,shade(bag,1.31),5);
    }
    m.box({0,-.278,1.182},{.059,.01,.033},style%2?flax:seam);
    m.tube({.165,-.161,.999},{.166,-.158,1.171},.032,shade(bag,1.61),6);
    m.tube({.166,-.156,1.171},{.166,-.155,1.198},.028,bright,6);
   }
  }
 }
 void arm(Mesh&m,int s){
  V shoulder(.18*b*s,.0,1.411),elbow(.227*b*s,-.019,1.135),wrist(.219*b*s,.068,.902);
  if(ride){shoulder+=V(0,.068,.031);elbow={.27*s,.146,1.211};wrist={.219*s,.261,1.07};}
  else if(phone||idle&&style%3==0){
   elbow={.206*s,.122,1.156};wrist={.059*s,.297,phone?1.29:1.34};
  }else if(run){elbow={.211*s,-.066,1.144};wrist={.177*s,.147,1.217};}
  else if(!idle&&style%3==1&&s==1){elbow={.234,.052,1.137};wrist={.121,.136,1.349};}
  else if(idle&&s<0){elbow+=V(-.036,-.032,0);wrist={-.154,.084,1.043};}
  if(!ride&&!idle)m.fx=fxcode(s>0?27:28,!run&&style%3==1&&s>0?.1:1);
  limb(m,shoulder,elbow,.072*b,.063*b,coat);
  m.orb(shoulder,{.077*b,.076,.067},coat,hi?9:6,5);
  V w=unit(wrist-elbow);
  limb(m,elbow,wrist-w*.027,.063*b,.047*b,coat);
  if(hi){
   m.tube(wrist-w*.067,wrist-w*.009,.049*b,trim,8);
   if(run)m.tube(shoulder+X*.071*s,elbow+X*.062*s,.008,bone,5);
  }
  if(ride||idle||run)m.orb(wrist,{.037,.049,.044},skin,hi?8:5,4);
  else m.oval(wrist-w*.021,wrist+w*.135,.033*b,.044,skin,hi?8:5,5);
  if(phone&&s==1){
   m.obox({0,.312,1.305},X*.082,V(0,.013,-.004),V(0,.055,.147),frame);
   m.obox({0,.304,1.306},X*.069,V(0,.004,-.002),V(0,.051,.131),M(SCREEN,0x628d97));
  }
  m.fx=0;
 }
 void build(Mesh&m){
  legs(m);
  if(ride||run){
   float angle=ride?-.443f:-.176f;
   V u=V(0,-sinf(angle),cosf(angle));
   m.set(Transform((ride?V(0,-.155,.988):Z*.934)-u*.934f,X,cross(u,X),u));
  }
  torso(m);
  if(ride||run)m.reset();
  for(int s:{-1,1})arm(m,s);
  if(ride)bicycle(m,style%6,hi,false);
  m.reset();
 }
};
}
