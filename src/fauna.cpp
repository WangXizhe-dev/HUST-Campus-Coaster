#include "geometry.hpp"
u32 snowy=M(CLOTH,0xf7f5ee),cream=M(CLOTH,0xe5dfd3),ink=M(CLOTH,0x212029),umber=M(CLOTH,0x413837),jet=M(PAINT,0x0a1014),tangerine=M(PAINT,0xc86b27);
void swan(Pack&out){
 Mesh m(0,154,ACTOR);
 m.orb({0,-.015,.099},{.229,.472,.221},ink,18,10);
 m.oval({0,-.58,.22},{0,.297,.153},.168,.134,ink);
 for(int s:{1,-1}){
  m.oval({s*.214,-.28,.12},{s*.117,.36,.163},.078,.122,shade(ink,1.108),13,7);
  for(int j=0;j<12;j++){
   float u=j/11.f;
   V a(s*(.123+u*.071),.217-u*.414,.215-.081*u),b(s*(.159+.052*u),-.305-u*.163,.344-u*.103);
   m.oval(a,b,.047,.051,shade(ink,rr(.804,1.315)),8,5);
   m.oval(b-Y*.011-Z*.051,b+V(.021*s,-.114,.068),.039,.029,shade(ink,rr(.9,1.3)),7,5);
  }
 }
 m.curve({{0,.259,.041},{0,.289,.193},{0,.338,.312},{0,.339,.414},{0,.307,.493},{0,.247,.581},{0,.239,.657},{0,.267,.73},{0,.324,.793},{0,.389,.799}},.05,ink,11);
 m.oval({0,.249,.161},{0,.357,.439},.069,.065,ink,12,7);
 m.orb({0,.385,.799},{.068,.097,.067},ink,13,7);
 m.frustum({0,.431,.804},{0,.557,.745},.039,.025,M(PAINT,0xe33523),11);
 m.tube({0,.527,.76},{0,.546,.75},.029,snowy,10);
 for(int s:{-1,1}){
  m.orb({s*.06,.42,.811},V(.011),jet,8,5);
  m.orb({s*.069,.423,.815},V(.003),cream,7,4);
 }
 ifstream file("swans.dat");float x,y,u,v;
 while(file>>x>>y>>u>>v){
  V f=unit(V(u,v)),r=-f.perp();
  m.instance(Transform(V(x,y,-.28),r,f,Z),V(rr(.94,1.18)),7,{66.8,len(V(u,v)),6.f,2.366});
 }
 out.add(m);
}
void wing(Mesh&m,int s,bool heron){
 u32 main=heron?snowy:ink;
 auto pt=[&](float d,float u){
  float a=.216f*sinf(PI*d)+.092f-.336f*pow(d,2.96);
  float w=(.293-.091f*d*d)*(1-.66f*powf(d,9));
  float h=.064f*sin(PI*d)-.032f*pow(u-.26f,2);
  return V(s*(.038+d*.67),a-u*w,h);
 };
 for(int j=0;j<16;j++){
  float d=j/16.f,q=d+.0625;
  auto point=[&](float d,float u){m.fx=fxcode(31,min(1.f,d*2.7f),d);return m.vert(pt(d,u),Z,shade(main,u>.5?.931:1.),d,u);};
  for(int k=0;k<3;k++){
   auto a=point(d,k/3.f),b=point(q,k/3.f),c=point(q,(k+1)/3.f),e=point(d,(k+1)/3.f);
   m.qidx(a,b,c,e);
  }
  m.fx=fxcode(31,min(1.f,d*2.7f),d);
  V root=pt(d,.454),p=pt(d,.998);
  m.oval(root,p+V(s*(.028+.179*d*d),-.053-.085*d,.019),.026,.012,shade(main,rr(.86,1.02)),6,4);
 }
 m.fx=0;
}
void flight(Pack&out,bool heron){
 Mesh m(0,229,ACTOR);
 for(int s:{1,-1})wing(m,s,heron);
 if(heron){
  m.oval({0,-.341,0},{0,.232,.052},.09,.104,snowy,10,7);
  m.curve({{0,.055,.029},{0,.182,.037},{0,.244,.089},{0,.206,.135},{0,.154,.156},{0,.142,.219},{0,.251,.254}},.039,snowy,9);
  m.orb({0,.258,.246},{.052,.074,.044},cream,9,6);
  m.frustum({0,.304,.247},{0,.463,.229},.024,.002,tangerine,8);
  for(int s:{1,-1}){
   m.oval({.027*s,-.145,.011},{.061*s,-.331,.035},.055,.027,cream);
   m.tube({.031*s,-.17,-.05},{.048*s,-.538,-.067},.009,ink,5);
   m.orb({.047*s,.278,.253},V(.009),jet,7,4);
   for(int i=-1;i<=1;i++)m.tube({.048*s,-.538,-.067},{.048*s+i*.018,-.606,-.082},.005,tangerine,4);
  }
 }else{
  m.oval({0,-.312,-.013},{0,.198,.033},.093,.079,ink);
  m.oval({0,-.13,-.069},{0,.205,.019},.071,.051,cream);
  m.orb({0,.19,.036},{.077,.087,.071},ink,8,5);
  for(int s:{1,-1})m.tri({0,-.046,.021},{.198*s,-.51,.016},{0,-.298,.02},ink);
  m.frustum({0,.233,.02},{0,.291,.006},.046,.002,ink,6);
 }
 ofstream poses(heron?"egret.dat":"swift.dat");
 auto group=[&](V p,float at,float yaw,float v,float span,int n){
  V x=polar(yaw*deg),y=x.perp();
  for(int j=0;j<n;j++){
   float size=span*rr(.928,1.083);
   V f=unit(y+Z*rr(.026,.091)),u=cross(x,f);
   float a=at+.0681f*j;
   V q=p+(j?x*rr(-6.45,6.45)+Z*rr(-1.64,2.42)-y*(j*1.836+rr(-.5,.25)):O);
   poses<<q.x<<" "<<q.y<<" "<<q.z<<" "<<f.x*v<<" "<<f.y*v<<" "<<f.z*v<<" "<<a<<" "<<size<<"\n";
   m.instance(Transform(q,x*size,f*size,u*size),V(rr(.91,1.04)),3.f,{a,v/size,6.9f,v*6.9f});
  }
 };
 if(heron){
  group({-397.53,539.3,8.48},42.38,-64,7.69,1.036,2);
  group({1643,965,5.97},122.53,85.f,7.194,1.061,2);
  group({1354.9,686.8,5.43},167.99,36.f,5.55,1.042,2);

  group({350.61,291.85,7.42},70.71,57.f,8.1,1.034,1);
 }else{
  group({31,239,50.5},10.98,-103,10.2,.242,6);
  group({-282,539,45},38.19,138,10.3,.248,5);
  group({1373,1138,54},129.5,-125,9.15,.217,5);
  group({1512,522,74},157.15,-65,9.916,.245,5);
  group({176,254,52},64.2,-112,10.113,.255,4);
 }
 out.add(m);
}
void game(Pack&out){
 Mesh b(0,172,ACTOR);b.orb(O,V(.111f),snowy,13,8);
 for(int j=0;j<12;j++){
  V n=polar(j*2.4f);float z=(j-5.5f)/6;
  n=unit(n*sqrt(1-z*z)+Z*z);
  V u=unit(cross(n,Z)),v=cross(n,u);
  for(int l=0;l<5;l++){
   auto pos=[&](int i){return n*.106f+u*(.032f*cosf(i*tau/5))+v*(.032f*sinf(i*tau/5));};
   b.tri(n*.113,pos(l),pos(l+1),ink);
  }
 }
 b.instance(Transform(V(592.44f,224.441f,.242f)),V(1),8,{77.38,0,0,30});
 out.add(b);
}
int main(){Pack world("fauna");swan(world);flight(world,true);flight(world,false);game(world);}
