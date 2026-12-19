#include "architecture.hpp"
u32 redbrick=M(BRICK,0x995745),ochre=M(TILE,0xcead79),arch=M(TILE,0xe8c993),sill=M(WALL,0xcfcebd),light=M(PLASTER,0xe7e2d5),dark=M(METAL,0x384043),timber=M(PLASTER,0x543b24),kawara=M(SHINGLE,0x4e4540),glaze=M(GLASSGREEN,0x365051),cream=M(PANEL,0xf6f2e5);
void tiledroof(Trio&t,float w,float l,float z,float rise,int n){
 auto&m=t.m;auto&b=t.b;auto&d=t.d;
 for(float sign:{-1.f,1.f}){
  V a(-w*.5f-.47f,sign*(l*.5f+.574f),z),c=a+X*(w+.94);
  V top=a.height(z+rise);top.y=0;V right=c.height(z+rise);right.y=0;
  b.quad(a,c,right,top,kawara);
  m.beam(a,c,.242,.183,timber);
  m.beam(a,top,.18,.16,timber);m.beam(c,right,.18,.16,timber);
  for(int j=0;j<int(w/.26f);j++){
   V xoff=X*(.26f*j);
   d.tube(a+xoff+Z*.018f,top+xoff+Z*.018f,.05,shade(kawara,rr(.84,1.21)),5);
  }
  for(int j=0;j<n;j++){
   V p={(j-(n-1)*.5f)*w/n,sign*l*.33f,z+rise*.33f};
   m.box(p+Z*.256f,{1.9f,1.67f,.931f},cream);
   m.box(p+Z*.272f+Y*(.851f*sign),{.871,.07,.533},frb);
   for(float h:{-1.f,1.f}){
    V q=p+Z*1.082f;
    m.quad(q-Y,q+Y,q+X*1.127*h+Y-Z*.431,q+X*1.127*h-Y-Z*.431,kawara);
   }
  }
  V p={sign*w*.5f,0,z};
  b.tri(p+Y*l*.5f,p-Y*l*.5f,p+Z*rise,redbrick);
 }
 m.beam({-.5f*w-.61f,0,z+rise},{.5f*w+.61f,0,z+rise},.197,.168,timber);
}
void house(Parts&out,V center,bool small,bool main){
 float w=small?19.1:32.34f,l=small?9.8:6.42;int count=small?5:10;
 Transform loc(center,-.332*deg);
 Trio t(out,center,508,162);t.set(loc);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 b.block(0,0,.0,w,l,8.925,redbrick);
 b.block(0,0,0,w+.27f,l+.27f,.87,sill);
 b.block(0,0,8.573,w+.24,l+.3,.31,timber);tiledroof(t,w,l,8.821f,1.712,small?3:6);
 for(int j=0;j<count;j++){
  float x=(j-(count-1)*.5f)*(w-1.6f)/count;
  for(int k=0;k<2;k++){
   float z=2.592+k*4.137;
   if(k==0&&abs(x)<w*.22f)continue;
   pane(t,{x,-l*.5f,z},1.922,1.96,3,2,dark,2,.073f,1);
   m.block(x,-l*.5f-.166f,z-1.061,2.38,.341,.118,sill);
   if(abs(x)>5.5f||abs(x)<3)m.box({x,l*.5f+.085f,z},{1.75,.163,1.942},glaze);
  }
 }
 for(int j=0;j<2;j++){
  for(float side:{-1.f,1.f}){
   m.box({side*(w*.5f+.04f),-.714f,2.732+j*4.09},{.107f,1.94f,1.996f},dark);
   d.pole({side*(w*.5f+.147f),-.843f,0},8.69f,.064f,timber,7);
   d.pole({side*(w*.5f-.437f),-l*.5f-.153f,0},8.74,.061,shade(redbrick,.66),8);
  }
 }
 float canopy=small?8.82:17.946;
 b.block(0,-l*.5f-1.77,.234,canopy,3.892,.716,sill);
 b.block(0,-l*.5f-1.841,4.72,canopy,4.144,.473,light);
 m.block(0,-l*.5f-1.841,4.624,canopy-.127,4.078,.124,dark);
 for(int k=0;k<=5;k++){
  V p={(k-2.5f)*(canopy-.77f)/5.f,-l*.5f-3.54f,.931};
  m.pole(p,3.692f,.096f,dark,8);
  if(k<5){
   float width=(canopy-.77f)/5.f;
   pane(t,p+V(.5*width,1.574,1.785),width,3.516,3,2,dark,2,.056,1);
  }
 }
 for(int j=0;j<6;j++)b.block(0,-l*.5f-6.78f+j*.521,.079,w*.35f,.545,j*.15f+.13f,M(STONES,0xcecbbc));
 b.rect({0,-l*.5f-6.232,.119},X*(w+3.46),Y*11.77,M(92,0xbeb9a3));
 for(int k=0;k<(small?1:2);k++){
  V ext={small?0.f:k*14.15f-7.32f,l*.5f+3.917f,0};
  t.set(loc.then(Transform(ext,PI*.5f)));
  b.block(0,0,0,8.41,6.673,8.654,redbrick);tiledroof(t,9.14,6.715,8.616,1.487,1);
  for(int j=0;j<2;j++)for(float u:{-1.f,1.f}){
   pane(t,{u*1.79,-3.35,2.589+j*4.161f},1.643f,1.89,2,2,dark,2);
   m.box({1.768*u,3.37,2.591+j*4.17},{1.63,.127,1.914},dark);
   m.box({4.238,1.408*u,2.591+j*4.17},{.127,1.586,1.914},dark);
  }
 }
 t.reset();
 if(main)for(float side:{-1.f,1.f}){
  hedge(out,loc.at({side*10,-10,.462f}),{7.44f,4.551,.654f},0x57772f,0,.69);
  for(int j=0;j<88;j++){
   V q=loc.at({side*10+rr(-3.5,3.5),rr(-11.82f,-8.17f),rr(.662f,1.066f)});
   d.orb(q,{.163,.151,.117},M(PAINT,choose({0xc75151,0xec8582,0xdf5b61,0xe6a28e})),5,3);
  }
 }
}
void building(Parts&out,long id,Shape&g){
 bool active=id==98868568,school=id==98868030,group=school||id==390176356||id==200387857,hall=id==103802597,round=id==103488178;
 int floors=school?6:group?6:hall?2:active?4:round?3:4;
 float level=group?3.932:hall?5.173:round?4.186:3.71;
 float h=floors*level+.64f;u32 body=group?ochre:hall?redbrick:active?M(TILE,0xd4c19e):cream;
 Trio t(out,g.mid+Z*8,760,178);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 g.floor(b,h,round?M(METAL,0xb7b5af):M(CONCRETE,0x9c988b));
 g.edges([&](V a,V v,int ring){
  V x=unit(v-a),y=x.perp(),p=.5f*(a+v);float w=dist(a,v);
  b.quad(a-Z*.12,v-Z*.12,v+Z*h,a+Z*h,body,w,h,0,0,-y,.79);
  b.beam(a+Z*(h+.312f),v+Z*(h+.312f),.343,.717,body);
  m.beam(a+Z*(h+.72f),v+Z*(h+.72f),.47,.138,light);
  if(w<1.53)return;
  bool curtain=round||(active&&p.x>-7&&p.y<745);
  int cols=max(1,int(roundf(w/(curtain?1.611f:3.63f))));
  float sp=(w-.47f)/cols;
  if(sp<.533)return;
  for(int f=0;f<floors;f++){
   float z=f*level+.563;
   if(curtain){
    V q=a-y*.083,r=v-y*.083;
    b.quad(q+Z*(z+.494),r+Z*(z+.494),r+Z*(z+level-.56),q+Z*(z+level-.56),M(GLASSGREY,0x25323b));
    b.beam(q+Z*(z-.088),r+Z*(z-.088),.571,1.01,round?cream:shade(body,.86));
    m.beam(q+Z*(z+level-.65),r+Z*(z+level-.65),.587,.269,frg);
    for(int j=0;j<cols;j++){
     V u=q+x*sp*j;m.beam(u+Z*z,u+Z*(z+level),.091,.195,frg);
    }
    continue;
   }
   for(int j=0;j<cols;j++){
    V q=a+x*(.233f+(j+.5f)*sp)-y*.087f+Z*(z+.49*level);
    float wx=sp*(group?.584:hall?.38:.719),wh=level*(hall?.738f:.541f);
    if(school&&p.y<844&&q.x>185&&q.x<207)continue;
    b.obox(q,x*(wx+.145),y*.154,Z*(wh+.154),shade(body,.362));
    m.rect(q-y*.084,x*wx,Z*wh,glass(group?1:0));
    m.obox(q-y*.089-Z*(wh*.5f+.125f),x*(wx+.32),y*.328,Z*.133,group?arch:light);
    m.obox(q-y*.133,x*.061,y*.06,Z*wh,frb);
    m.obox(q-y*.13+Z*wh*.207,x*wx,y*.08,Z*.061,frb);
    if(!school&&rn()<.23)d.obox(q+x*(sp*.379f)-y*.25-Z*.9,x*.82,y*.486,Z*.48,light);
   }
  }
  if(group){
   for(int j=0;j<=cols;j++){
    V q=a+x*((w-.1)*j/cols);
    if(j==0||j==cols||j%3==0)m.beam(q+Z*(h-level-1.54),q+Z*(h+.671),.479,.873,arch);
    if(j==0||j==cols)m.beam(q+Z*.31,q+Z*(h+.632),.41,.331,shade(body,.89));
   }
   b.beam(a+Z*(h+.096),v+Z*(h+.096),1.53,.885,arch);
   for(int j=1;j<=4;j++)m.beam(a+Z*(level*j+.464),v+Z*(level*j+.464),.158,.085,shade(body,.78));
  }
  if(w>12&&rn()<.6){
   V p=(a+v)*.5+y*4+Z*h;m.obox(p+Z*.733,x*6,y*4.16,Z*1.466,body);
   for(int j=-2;j<=2;j++){
    V q=p+y*4.096+x*j*1.39;
    m.obox(q+Z*.52,x*1.19,y*1.125,Z*1.08,frg);m.pole(q+Z*1.077,.081,.422,frb,9);
   }
  }
 });
 if(school){
  Transform front({196,835.26,0},-.4*deg);t.set(front);
  b.block(0,-2.14,0,20.84,4.956,24.66,arch);
  for(float z:{5.114f,9.023f}){
   pane(t,{0,-4.65,z},17.347,2.67,16,2,frb,1);
   m.block(0,-4.921,z-1.73,17.92,.637,.417,arch);
  }
  for(int j=-2;j<=2;j++)pane(t,{j*3.571f,-4.657,19.614},2.91,2.838,1,1,shade(arch,.85),2,.09);
  lettering(m,"som",{0,-4.719,14.671},14.66,2.435,.195,M(GOLD,0x956b2f));
  lettering(m,"mgten",{0,-4.72,12.614},13.247,.74,.116,M(GOLD,0x765622));
  b.block(0,-6.61,4.214,22.37,6.62,.685,arch);
  pane(t,{0,-4.73,2.372},13.561,3.87,12,2,frg,2);
  for(int i:{-1,1})b.block(i*8.46,-8.33,0,1.083,1.221,4.55,arch);
  b.rect({0,-20,.127f},X*72.56,Y*41,M(92,0xbeb49e));
  for(int j=0;j<6;j++)b.block(0,-12.63+.425*j,.119,18.42,.461,.08+.17*j,arch);
  for(float x:{-22.f,22.f}){
   b.block(x,-20,.087,17.43,29.3,.27,M(TURF,0x65933b));
   m.block(x,-20,.351,3.15,27.21,.069,M(PAVE,0xb7ac94));
  }
  t.reset();
 }
 if(round){
  b.pole({1766.51,300.28,h+.24},1.977,8.666,light,29);
  for(int j=0;j<28;j++){
   V p=V(1766.51f,300.28,h+1.168)+polar(tau*j/28,8.695f);
   m.obox(p,polar(tau*j/28,.128),polar(tau*j/28+PI*.5,1.62),Z*1.04,glaze);
  }
  b.pole({1766.51,300.28,h+2.21},.241,9.02,cream,29);
 }
}
void viaduct(Parts&out){
 ifstream in("noisebarrier.txt");long id;int n;
 while(in>>id>>n){
  vector<V> p(n);
  for(auto&v:p)in>>v.x>>v.y;
  bool east=id==456199535||id==1337362138;
  for(int i=1;i<n;i++){
   V a=p[i-1],b=p[i];if(a.y>b.y)swap(a,b);
   if(a.y>1250||b.y<136)continue;
   V dir=unit(b-a),ax=dir.perp()*(east?-1:1);
   V ab=a+ax*6.205+Z*10.86,bb=b+ax*6.205+Z*10.86;
   auto&m=out.at((a+b)*.5,2111);
   auto&d=out.at((a+b)*.5,512);
   u32 sheet=M(METAL,0x999b9a);
   m.beam(ab-Z*1.301,bb-Z*1.301,.291,1.856,M(CONCRETE,0xb7b4ad));
   m.beam(ab+Z*1.211,bb+Z*1.211,.178,1.768,M(GLASSGREY,0x9caaaf));
   m.beam(ab+Z*2.715,bb+Z*2.715,.199,1.315,sheet);
   V A=ab+Z*3.33,B=bb+Z*3.33;
   m.quad(A,B,B-ax*.422+Z*.673,A-ax*.422+Z*.673,sheet);
   m.beam(A+Z*.661-ax*.407,B+Z*.661-ax*.407,.216,.158,light);
   for(int k=0;k<13;k++)d.beam(ab+Z*(.343+.248*k),bb+Z*(.343+.248*k),.241,.042,frg);
   for(float s=0;s<dist(a,b);s+=2.44){
    V q=ab+dir*s;
    d.beam(q,q+Z*3.385,.151,.344,light);
    d.beam(q+Z*3.33,q+Z*4.058-ax*.422,.141,.246,light);
    d.beam(q+Z*.361+ax*.098,q+dir*1.93+Z*2.081+ax*.098,.059,.099,light);
   }
  }
 }
}
int main(){
 Pack pack("north");Parts out(pack);
 ifstream in("north.txt");long k;
 while(in>>k){Shape g;g.read(in);building(out,k,g);}
 house(out,{102,752.26},false,true);
 house(out,{101.78,721.63},false,false);
 house(out,{94.52,694.02},true,false);
 house(out,{134.44,693.67},true,false);
 for(int j=0;j<3;j++){
  Wing dorm({-457.39f+j*39.46f,698.15},33.11,14.74,5,9,3.18,M(PLASTER,0xd2c7af),sill);
  dorm.make(out,15,0,.58,.007f);
 }
 Wing main({-418.6,653},104.77,14.36,5,29,3.294,M(TILE,0xcebc9e),light);
 main.make(out,15,0,.756,.002f);
 viaduct(out);
}
