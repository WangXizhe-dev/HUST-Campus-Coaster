// North-facing flats on the south side of Yuyuan Avenue and their end walls on
// Dong San Road. Existing cadastral outlines. Balcony bays are a visual estimate from the ride.
namespace OldHomes{
const u32 cream=M(PLASTER,0xe1d7bd),dust=M(PLASTER,0xbcaf9f),sill=M(91,0xc1b7ac),uPVC=M(PAINT,0xdbded7),zinc=M(METAL,0xa5a6a2),tea=M(PLASTER,0xb9a184),dark=M(METAL,0x41484c);
bool make(Parts&o,const Shape&g,int floors,long id){
 if(!(id==1023153406||id==1023153407||id==1023153355||id==1023153380||id==1023153381||(id>=1023153409&&id<=1023153411)))return false;
 unsigned preserve=sr;sr=id;
 V p=g.mid;float width=dist(g.pts[1],g.pts[2]),depth=dist(g.pts[1],g.pts[0]);
 auto&b=o.at(p,3500,0,0,120);auto&m=o.at(p,385);auto&d=o.at(p,166);
 V a=unit(g.pts[2]-g.pts[1]);if(a.x<0)a=-a;
 Transform tf(p,a,a.perp(),Z);
 b.set(tf);m.set(tf);d.set(tf);
 float step=3.014f,h=step*floors+.61;
 bool south=id==1023153406||id==1023153407;
 u32 main=south?cream:M(PLASTER,id%2?0xd5c9b4:0xe1d4be);
 b.block(0,0,-.09,width,depth,h+.09,main);
 b.block(0,0,-.04,width+.132,depth+.131,1.06,dust);
 b.block(0,0,h-.125,width+.508,depth+.501,.248,sill);
 b.block(0,0,h+.078,width-.578,depth-.52,.21,M(92,0x938d83));
 for(int k=0;k<=floors;k++)m.block(0,0,.345+step*k,width+.026,depth+.042,.047,shade(main,.716));
 int bay=max(2,int(round(width/10.65)));
 float dx=width/bay;
 auto pane=[&](V c,float w,float high,int n,int side,bool grating){
  V ax=X*float(-side),to=Y*side;
  u32 window=M(GLASSGREY,choose({0x56666a,0x737c79,0x415459,0x373d3f,0x8e9490}));
  m.rect(c+to*.029,ax*w,Z*high,window);
  m.box(c-Z*(high*.5f)+to*.038,{w+.153,.192,.089},sill);
  m.box(c+Z*(high*.5f)+to*.054,{w+.076,.156,.093},uPVC);
  for(int l=0;l<=n;l++)m.box(c+to*.060+ax*((l*1.f/n-.5f)*w),{.047,.083,high},uPVC);
  d.box(c+to*.075+Z*(.277*high),V(w,.047,.045),uPVC);
  if(grating){
   for(int l=-6;l<=6;l++)d.box(c+to*.182+ax*(l*w/12.f),{.013,.012,high+.1},dark);
   for(float u:{-.46f,-.27f,.23f,.45f})d.box(c+to*.177+Z*(u*high),{w+.106,.025,.021},dark);
  }
 };
 for(int sg:{-1,1}){
  float face=sg*depth*.5;V to=Y*sg;
  for(int i=0;i<bay;i++){
   float cell=(i-(bay-1)*.5f)*dx;
   V entry(cell,face,.14);
   b.block(cell,face+sg*.178,.125,2.034,.471,h-.247,shade(main,rr(.83,1.04)));
   b.block(cell,face+sg*.446,.099,1.322,.168,2.326,dark);
   m.block(cell,face+sg*.909,2.46,2.45,1.179,.138,sill);
   m.block(cell,face+sg*.764,.024,1.71,.774,.163,dust);
   for(int k=0;k<floors;k++){
    V ref=entry+Z*(k*step+1.788);
    if(k>0)pane(ref+to*.423-Z*.369,.858,1.53,2,sg,false);
    for(int sign:{-1,1}){
     V center=ref+X*(sign*dx*.255);
     V second=ref+X*(sign*dx*.415);
     if(k==0){
      pane(center,1.42,1.202,2,sg,true);
      pane(second,.708,1.29,1,sg,false);
      continue;
     }
     bool glazed=rn()<.724;


     u32 apron=M(PLASTER,choose({0xd6c7a9,0xd7cdb8,0xaba7a2,0xc1b5a4,0xe6d5b4,0xaab5b5}));
     if((i*3+sign+k)%7==0)apron=M(TILE,0x618591);
     V foot=center+to*.52-Z*1.547;
     float w=1.922;
     b.box(foot,{w+.17,1.166,.152},sill);
     m.box(foot+Z*.506+to*.441,{w,.131,.924},apron);
     for(int side:{-1,1}){
      m.box(foot+Z*.469+X*(side*w*.465),{.138,1.017,.941},shade(apron,.837));
      m.box(foot+Z*1.913+X*(side*w*.465)+to*.412,{.079,.087,1.967},zinc);
     }
     if(glazed)pane(center+to*1.021+Z*.262,1.841f,1.768,3,sg,(k+i)%8==1);
     else{
      pane(center,1.504,2.09,2,sg,false);
      for(int l=-7;l<=7;l++)d.pole(foot+Z*.874+X*(l*.124)+to*.536,.362,.009,dark,5);
      m.box(foot+Z*1.211+to*.53,{1.91,.051,.041},zinc);
      d.box(foot+Z*2.265+to*.223,{1.93,.027,.027},zinc);
     }
     m.box(center+Z*1.33+to*.67,{2.123,1.39,.095},zinc);
     u32 canopy=M(METAL,choose({0x2c5157,0x344759,0x5e665f,0x30635f,0x3b5950,0x72706b,0x323f5b}));
     m.beam(center+Z*1.271+to*1.043,center+Z*1.162+to*1.412,2.116,.068,canopy);
     pane(second,.724,1.579,1,sg,k<=1);
     if(rn()<.628){
      V q=second+to*.205-Z*1.113;
      m.box(q,{.749,.382,.464},M(PAINT,0xdcd7cc));
      d.tube(q+to*.187,q+to*.206,.186,zinc,13);
      for(int j=-3;j<=3;j++)d.box(q+to*.21+Z*(j*.054),{.631,.02,.016},sill);
     }
    }
   }
   V pipe=entry+X*(dx*.49)+to*.113;
   m.pole(pipe,h-.06,.055,zinc,9);
   for(int k=0;k<floors;k++)d.pole(pipe+Z*(k*step+.59),.059,.078,dark,9);
  }
  // The exposed gable end on East Third Road is largely solid.
  V end(sg*(width*.5+.027),0,0);
  for(int k=1;k<floors;k++){
   m.box(end+Z*(k*step+.27),{.037,depth-.07,.053},shade(main,.762));
   V c=end+Z*(k*step+1.76)-Y*1.269;
   if(id==1023153381&&k%2)m.box(c+Z*.185,{.081,.823,1.193},M(GLASSGREY,0x424e51));
  }
  for(int j:{-1,1})m.pole(end+X*(sg*.07)+Y*(j*(depth*.5-.274)),h,.064,sill,8);
  m.box(end+Z*2.875,{.08,.57,.291},M(PAINT,0xb69232));
  if(sg>0)for(int k=0;k<bay;k++)b.box({(k-(bay-1)*.5f)*dx,sg*.537,h+.656},{2.247,2.213,1.126},dust);
 }
 b.reset();m.reset();d.reset();
 sr=preserve;return true;
}
}
