// Ground floors seen approaching the underpass. In May's continuous eastbound
// ride (BV1du5j63Epa, 4:14 through 4:21) the north side still has raised entries.
// South of the crossing the glazing gives way to small masonry entrance bays.
namespace SlopeEntry {
void texture(Parts &o){
 auto&m=o.at({965,878},319);auto&d=o.at({965,878},152);
 u32 jamb=M(METAL,0x554d47),stone=M(SLAB,0xa49484),red=M(PLASTER,0x965342);
 u32 warm=M(PANEL,0xd9ceb8),bone=M(PLASTER,0xdbd5c4),flat=M(PAVE,0x99968e);
 u32 blue=M(GLASSGREY,0x47525b),coal=M(PAINT,0x414347);
 // Bollards between the paved footway and the cycleway.
 for(float x:{916.5f,919.76f,923.61f,925.93f}){
  V p(x,879.696f+.015f*(926-x),.177);m.pole(p,.133,.238,flat,16);
  m.orb(p+Z*.271,{.218,.218,.219},stone,18,11);
 }
 // Step backs follow the edge of the actual row; no speculative business labels.
 for(auto [l,r,y,kind]:vector<tuple<float,float,float,int>>{
   {924.31,936.4,874.35,1},{936.5,951.8,873.79,2},
   {951.9,960.69,873.67,3},{960.83,970.94,873.85,0},
   {971.18,977.81,874.01,3},{977.96,991.06,874.07,1},
   {991.15,1006.01,874.43,2},{1006.15,1018.18,874.29,1}}){
  float w=r-l,c=(l+r)*.5f;
  u32 tone=(kind==2?warm:kind==1?red:kind==3?M(PLASTER,0xbd7b5b):M(PANEL,0xc6bca7));
  m.block(c,y+.235f,.154,w-.17,.48,4.17,tone);
  for(int j:{1,-1}){
   V p(c+j*(w*.5f-.239f),y+.253f,.176);
   m.box(p+Z*3.49,{.36,.477,6.98},kind==1?tone:bone);
   m.box(p+Z*.396+Y*.193,{.476,.472,.792},stone);
   for(float z:{3.966f,6.92f})m.box(p+Z*z,{.51,.59,.153},bone);
  }
  m.block(c,y+.409f,4.19,w+.12,.322,.173,bone);
  if(kind==2){
   // Plain glass returns and a recessed framed entrance, fascia blank in the recent ride.
   m.block(c,y+.477,.168,w*.899,.147,3.151,blue);
   m.block(c,y+.443,3.292,w*.91,.284,.778,M(PLASTER,0xaaa197));
   m.block(c,y+.592,3.901,w*.89,.168,.077,M(PAINT,0xaaa594));
   int n=int(roundf(w/1.563f));
   for(int i=0;i<=n;i++)m.block(c+(.5f-i/float(n))*w*.902,y+.556,.161,.075,.122,3.157,jamb);
   for(float h:{.29f,2.83f,3.17f})m.block(c,y+.561,h,w*.91,.093,.068,jamb);
   m.block(c,y+.469,3.225,w*.91,.468,.117,warm);
   for(int s:{-1,1})d.block(c+s*.157,y+.652,1.052,.039,.074,1.019,jamb);
  }else{
   float door=l+.492*w,wd=min(2.453f,w*.283f);
   auto y1=y+.54f;
   float rise=l<939?.23f:.577f;
   m.block(door,y1,rise,wd,.124,3.074,kind?M(GLASSGREY,0x23313c):blue);
   for(int side:{-1,1}){
    m.block(door+side*(wd*.5+.11),y1,rise-.06,.241,.291,3.23,bone);
    for(int j=1;j<4;j++)d.block(door+side*(wd*.5+.11),y1+.157,rise+.782*j,.286,.039,.085,warm);
    d.block(door+side*.116,y1+.124,rise+.752,.043,.056,1.115,jamb);
   }
   m.block(door,y1,rise+3.048,wd+.727,.382,.165,bone);
   m.block(door,y1+.063,rise+.03,.061,.116,3.021,jamb);
   m.block(door,y1+.066,rise+2.59,wd,.102,.052,jamb);
   if(kind==3||kind==1&&l>951){
    V p(door,y1+.157,rise+3.21f);
    m.tri(p-X*1.438,p+Z*.746,p+X*1.438,stone);
    for(int j:{1,-1})m.beam(p+X*(1.455f*j),p+Z*.755,.29,.152,bone,Y);
   }
   if(w>8)for(int k:{-1,1}){
    V p(c+k*.342*w,y1,rise+1.668);
    float ww=min(1.372f,w*.145f);
    m.box(p,{ww,.11,2.071},blue);m.box(p-Z*1.059,{ww+.231,.36,.132},warm);
    for(int j=-4;j<=4;j++)d.box(p+Y*.077+X*(ww*j*.114),{.029,.045,2.085},jamb);
    m.box(p+Y*.059+Z*.381,{ww,.08,.071},jamb);
   }
   for(int i=0;i<3;i++){
    m.block(door,y1+.139+(.77f-i*.305f),.154,wd+.61,.326,(rise-.113f)*(i+1)/3,flat);
   }
  }
 }
 // The two-armed pole opposite the crossing is distinct from the curved street lamps.
 for(float x:{944.87f,973.69f,1003.16f}){
  V p(x,878.06,.19);m.frustum(p,p+Z*8.074,.099,.049,M(METAL,0x85827b),10);
  m.pole(p,.612,.162,M(PAINT,0x6c675f),10);
  for(int j:{-1,1}){
   float h=j==1?7.362f:6.503f;
   V u=V(.585f*j,.811f*j,0);
   V t=p+Z*(h+.612)+u*1.082;
   m.tube(p+Z*h,t,.032,jamb,8);
   m.tube(p+Z*(h-.252),t-u*.19,.024,jamb,7);
   m.tube(t-u*1.11-Z*.055,t+u*.515,.043,jamb,8);
   m.obox(t+u*.241,u*.661,u.perp()*.144,Z*.087,M(METAL,0x8e9391));
  }
 }
 // Small, clipped plantings separating the foot of the northern steps from the road.
 for(float x:{797.19f,814.13f,845.13f,860.87f,886.6f,914.38f,921.31f,933.02f,950.5f,962.33f}){
  float y=895.92f-(x-905.f)*.011f;
  V p(x,y,.191);m.box(p+Z*.292,{2.091,1.193,.585},M(BRICK,0x785946));
  m.box(p+Z*.592,{2.17,1.246,.106},stone);
  for(float u:{-.482f,.057f,.479f})m.orb(p+X*u+Z*1.095f,{.692,.629,.72},M(TURF,u>0?0x4c6833:0x3a5128),12,8);
 }
}
void caps(Mesh&m,V u){
 m.frustum(u+Z*.043,u+Z*.727,.313,.248,lemon,16);
 for(int k=0;k<16;k++)for(int j=0;j<3;j++){
  auto pt=[&](int x,int y){float h=(.115+.155*y);return u+polar(x*tau/16,.326-h*.094,h);};
  m.quad(pt(k,j),pt(k+1,j),pt(k+1,j+1),pt(k,j+1),(k+j)%2?red:white);
 }
}
}
