#include "architecture.hpp"
u32 warm=M(94,0xdbc19a), deep=M(94,0xb89f79), dark=M(94,0x965c39), cool=M(95,0xe5dfd3),con=M(CONCRETE,0x878685);
u32 wroof=M(METAL,0x5d797d),shadeGlass=M(GLASSGREY,0x1f292e),stil=M(DARKIRON,0x3a3835);
const Transform library(V(-176,509.8),PI/2);
void stonework(Trio&t,float x,float y,float z,float w,float h,float step=3.29f,float floor=3.89f){
 Mesh&m=t.m;Mesh&d=t.d;
 for(float a=x-w*.5f;a<=x+w*.5f+.002f;a+=step){
  d.box({a,y-.006,z+.5f*h},{.018,.013,h},M(METAL,0x7c7058));
 }
 for(float a=z;a<z+h+.003f;a+=floor)m.box({x,y-.007,a},{w,.017,.025},M(PAINT,0x8c7c60));
}
void plantroom(Mesh&m,Mesh&d,V a,float ht=1.22f,float w=1.065f,float k=1){
 m.box(a+Z*(ht*.5),{w,w,ht},M(PAINT,0xd4cfc2));
 m.pole(a+Z*ht,.071,w*.381,frb,14);
 for(int j=-4;j<=4;j++)d.box(a+V(j*w*.081,0,ht+.083),{.032f,w*.617,.015},frg);
 for(float s:{-1.f,1.f}){
  m.box(a+V(0,s*(w*.502),ht*.64),{w*.866,.021,ht*.535},frg);
  for(int i=1;i<7;i++)d.box(a+V(0,s*(w*.519),ht*(.91-i*.071)),{w*.854,.04,.028},frw);
  d.box(a+V(s*w*.414,0,.115),{.143,w*1.29,.146},stil);
 }
}
void roofline(Trio&t,V p,float w,float d,u32 roof,bool seam=true){
 auto&b=t.b;auto&m=t.m;auto&dt=t.d;
 b.box(p,{w,d,.159},roof);
 for(float s:{-1.f,1.f}){
  m.box(p+X*((w*.5-.147)*s)+Z*.302,{.288,d,.709},deep);
  m.box(p+Y*((d*.5-.147)*s)+Z*.302,{w,.288,.709},deep);
  m.box(p+X*((w*.5-.147)*s)+Z*.701,{.36,d,.088},roof);
  m.box(p+Y*((d*.5-.147)*s)+Z*.701,{w,.326,.088},roof);
 }
 if(!seam)return;
 for(float x=-w*.5+.42;x<w*.5-.26;x+=.485)dt.box(p+X*x+Z*.123,{.049,d-.53,.088},shade(roof,.78f));
 for(float y=-d*.5+4.6;y<d*.5-.2;y+=5.43)dt.box(p+Y*y+Z*.122,{w-.53,.056,.09},shade(roof,1.24));
}
void stripLight(Mesh&d,V p,float l){
 d.box(p,{l,.166,.073},frg);d.box(p-Z*.041,{l-.05,.118,.035},M(LAMP,0xffe7be));
}
void ribbon(Trio&t,float x,float y,float z,float w,float h,int count,bool louvers=false,u32 frame=0){
 Mesh&m=t.m;Mesh&d=t.d;float pitch=w/count;
 u32 paint=frame?frame:M(PAINT,0x3a342f);
 t.b.box({x,y-.063,z},{w+.108,.14,h+.134},M(PAINT,0x34302e));
 for(int i=0;i<count;i++){
  float rx=x+w*((i+.5f)/count-.5f);
  u32 surface=shade(choose({M(GLASSGREY,0x1d2024),M(GLASSBLUE,0x2e3638),M(GLASSGREEN,0x263438)}),rr(.8,1.15));
  m.rect({rx,y-.144,z},X*pitch,Z*h,surface);
  if(rn()<.23){
   float l=rr(.15,.93)*h;
   d.rect({rx,y-.153,z+.5f*(h-l)},X*pitch,Z*l,M(PAINT,choose({0x6e6d62,0x54534c,0x667371})));
  }
  m.box({rx-.5f*pitch,y-.163,z},{.063,.181,h+.071},paint);
  if(i%2)d.box({rx,y-.196,z+.15*h},{pitch,.074,.052},paint);
  if(i%3==0&&louvers)d.box({rx-.5f*pitch,y-.456,z+h*.5f+.185f},{.071,.96,.085},paint);
 }
 m.box({x+w*.5f,y-.163,z},{.078,.17,h+.035},paint);
 for(float s:{-1.f,1.f})m.box({x,y-.17,z+s*h*.5f},{w+.077,.136,.069},paint);
 if(louvers)for(int j=0;j<4;j++)m.block(x,y-.235-j*.207,z+.5*h+.22,w+.17,.14,.078,frb);
}
void libFront(Parts&out){
 Trio t(out,library.p,870,267);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 t.set(library);
 for(int j:{1,-1}){
  // End piers and side reading rooms. The upper floor steps outward on both sides.
  float x=j*20.77f;
  b.block(x,39.86,-.16,14.497,79.66,21.26,warm,31,.71);
  b.block(j*28.32,40.075,0,1.64,74.13,16.1,shadeGlass);
  b.block(j*28.765,39.79,15.43,2.36,79.58,5.73,warm);
  b.block(j*28.57,40.11,1.625,1.103,77.56,13.84,deep);
  b.block(j*21.435,39.74,20.49,15.82,79.45,.67,warm);
  m.block(x,-.13,.011,14.67,.45,.796,M(EVEN,0x8a765b));
  stonework(t,x,.03,0,14.496,21.16,3.31,3.788);
  for(float s:{-1.f,1.f})m.box({j*(28.17f+.46f*s),1.105,8.762},{.065,.126,13.272},frg);
  m.block(j*28.964,.449,0,.193,2.43,15.47,deep);
  ribbon(t,j*28.411,.846,8.18,.88,14.31,2);
  for(int i=1;i<5;i++)m.box({28.45f*j,.621,3.151*i},{1.09,.136,.103},frg);
  m.block(j*28.85,.0,15.41,2.2,.205,5.753,warm);
  V r(j*21.718,39.91,21.15);
  roofline(t,r,16.366f,79.65,wroof);
  for(int i=0;i<5;i++){
   V q=r+Y*(i*15.08-29.33)+Z*.102;
   m.box(q+Z*.098,{5.212,1.094,.274},frg);
   m.box(q+Z*.25,{5.1,1.062,.061},M(GLASSGREEN,0x88979a));
   for(int p=-2;p<=2;p++)d.box(q+V(p,0,.31),{.081,1.128,.139},frw);
  }
  // Curtainwalls and banks of external heat exchangers in both courts
  for(int side:{-1,1}){
   float ang=side*j*.5f*PI;
   float px=j*(side>0?29.20f:13.526f);
   t.set(library.then(Transform(V{px,39.81,0},ang)));
   int floors=side>0?5:5;
   for(int k=0;k<floors;k++){
    float z=2.49+k*3.785;
    if(side<0){
     ribbon(t,-side*j*1.58,0,z,70.8,1.99,53,true);
     for(int i=0;i<18;i++){
      float xc=-32.15+3.82*i;
      if(abs(xc)<10.91)continue;
      aircon(m,{xc,-.301,z+.259},&d,1.217);
      if(k==0)m.pole({xc+.697f,-.149,.36},19.36,.065,frw,7);
     }
     if(k==0){
      for(int i=0;i<17;i++){
       float xc=-32.19f+i*4.043f;
       if(abs(xc)<13.91)continue;
       m.block(xc,-.11,.04,.198,.558,19.9,deep);
      }
     }
    }else{
     ribbon(t,-1.3*j,0,z,68.81f,1.841,55,k<4);
     if(!k)for(int l=0;l<=17;l++)m.block(l*4.044-34.37,-.173,0,.138,.369,15.427,warm);
    }
   }
   if(side>0)m.block(0,.039,0,73.741,.26,20.451,warm);
  }
  t.set(library);
 }
 // Rectangular entrance, upper enclosed skywalk
 b.block(0,2.57,12.16,23.51,5.14,5.961,warm);
 b.block(0,3.75,11.64,21.886,4.148,.531,dark);
 stonework(t,0,0,12.18,23.51,5.921,2.23,2.981);
 for(int a:{1,-1}){
  b.block(a*11.237,2.57,-.09,1.039,5.14,12.32,warm);
  b.block(a*12.802,4.648,7.615,2.151,5.52,10.004,deep);
  ribbon(t,a*12.644,1.86,11.36,1.724,5.274,2);
  m.block(a*11.22,2.614,0,1.172,5.39,.421,M(91,0x75664f));
  m.block(a*11.206,3.195,11.419,1.414,4.173,.757,dark);
  stonework(t,a*11.245,0,.049,1.039,12.391,1.041,2.988);
 }
 b.block(0,4.63,8.143,22.02,3.817,1.823,warm);
 m.block(0,5.03,9.96,21.84,2.36,2.06,shadeGlass);
 ribbon(t,0,3.803,10.823,21.66,1.642,24);
 m.block(0,4.34,7.955,21.832,3.412,.192,shade(warm,.844));
 for(int i=-5;i<=5;i++){
  d.box({i*1.81f,4.351,7.958},{.062,3.495,.038},deep);
  if(i%2==0)stripLight(d,{i*1.81f,4.774f,7.924},.886);
 }
 roofline(t,{0,3.35,17.83},27,6.51,wroof);
 for(int j=-4;j<=4;j++)m.block(j*2.64,2.47,18.03,.308,.31,.498,frg);
 lettering(m,"libmark",{1.93,-.026,14.653},13.831,2.957,.142,M(METAL,0x302b28),X,Z,M(STEEL,0x463823));
 // Inner shaded entry court and transverse four-storey block
 b.block(0,57.28,0,27.111,16.7,15.996,warm);
 roofline(t,{0,57.31,15.873},27.04,16.71,wroof);
 for(int k=1;k<4;k++){
  for(float s:{-1.f,1.f})ribbon(t,6.022*s,48.921,2.316+k*3.824,11.544,1.76,8,true);
 }
 for(int j:{-1,1}){
  b.block(j*8.973,55.76,15.931,8.76,12.671,3.988,warm);
  roofline(t,{j*8.96f,55.74f,19.914},8.886,12.845,con,false);
 }
 b.block(0,43.48,.475,17.321,11.825,6.053,shadeGlass);
 ribbon(t,0,37.554,3.614,17.108,5.433,10,false);
 b.block(0,43.41,6.407,18.841,13.172,1.256,warm);
 for(float x:{-5.7f,0.f,5.7f}){
  m.block(x,37.76,.98,2.76,.185,3,shadeGlass);
  m.block(x,36.519,4.36,3.421,2.347,.156,frg);
  m.box({x,37.532,2.19},{.046,.114,2.817},frg);
 }
 auto&ivy=out.at(library.p,245,ALPHA|LEAVES);
 ivy.set(library);
 for(int j=0;j<106;j++){
  float x=rr(-9.25,9.25),z=7.761f,y=36.648;
  float l=rr(.147,1.76);
  for(float a=0;a<l;a+=.194){
   ivy.fx=fxcode(1,rr(.19,.43));
   ivy.rect({x+rr(-.109,.114),y+rr(-.143,.102),z-a},X*rr(.354,.561),Z*.49,M(FOLI,0x537132),1,1);
  }
 }
 ivy.reset();
 t.reset();
}
void libCourt(Parts&out){
 Trio t(out,library.p,600,220);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 t.set(library);
 u32 pale=M(92,0xc5b49b), red=M(91,0x7c4936),rim=M(91,0x574738);
 b.rect({0,-5.76,.112},X*26.86,Y*17.89,pale);
 for(int i=0;i<6;i++)m.block(0,i*.409+.06f,.106f+i*.149f,22.22,1.033,.185,M(92,0xa49b8d));
 m.block(0,26.055,.047,27.21,47.486,1.013,pale);
 for(float x=-11.05;x<=12;x+=3.66)m.box({x,25.246,1.072},{.076,45.756,.016},rim);
 for(float y=2.958;y<48;y+=5.7)m.box({0,y,1.077},{26.91,.068,.017},rim);
 for(int s:{1,-1}){
  m.block(s*9.251,25.77,1.061,6.728,20.21,.414,red);
  m.block(s*9.251,25.77,1.446,6.511,19.86,.14,M(DIRT,0x574134));
  m.block(s*9.251,25.77,1.558,6.511,19.86,.131,M(GRASS,0x667629));
  for(int a:{-1,1}){
   m.block(s*9.251+a*3.157f,25.77,1.357,.22,20.26,.317,rim);
   m.block(s*9.251,25.77+a*10.018f,1.357,6.41,.22,.317,rim);
  }
  for(int j=0;j<7;j++)m.pole({s*11.829f,16.669f+3.087f*j,1.223},.803,.089,frg,8);
  for(float h:{2.12f,1.873f})m.tube({s*11.829f,16.69,h},{s*11.829f,35.21,h},.028,frg,6);
  for(float x:{5.86f,9.76f}){
   d.tube({s*x,0,.28},{s*x,2.865,1.27},.05,frg);
   for(float y:{.26f,2.304f})d.pole({s*x,y,.219+y*.357f},.755,.038,frg);
   m.tube({s*x,0,1.015},{s*x,2.891,2.048},.039,frg);
  }
 }
 // irregular inscribed boulder in the east court
 V p(7.173,23.451,1.653);
 u32 rock=M(SAND,0x95846c);
 vector<V> a={{-1.076f,-.556f,0},{-.793f,-.691f,2.255f},{-1.116f,-.551f,3.24f},{-.312f,-.526f,4.229f},{.659f,-.571f,4.128f},{1.062f,-.526f,3.638f},{.726f,-.68f,1.9f},{1.128f,-.71f,0}};
 V center(.0,-.76,2.174);
 for(int i=0;i<a.size();i++){
  int j=(i+1)%a.size();
  b.tri(p+center,p+a[i],p+a[j],rock);
  m.quad(p+a[i],p+a[j],p+a[j]+Y*1.11,p+a[i]+Y*1.11,shade(rock,.78));
  m.tri(p+center+Y*1.39,p+a[i]+Y*1.11,p+a[j]+Y*1.11,rock);
 }
 lettering(d,"stone",p+V(0,-.764,2.252),.784,2.75,.031,M(PAINT,0x953422));
 // tiled forecourt and upper plaza
 b.rect({-36.97,-4.61,.079},X*70.6f,Y*9.02f,pale);
 b.rect({-47.81,2.31,.066},X*37.73f,Y*14.71f,pale);
 for(int j=0;j<8;j++)m.rect({-63.8+j*4.39,-1.31,.096},X*.517,Y*19.21,red);
 for(int j=0;j<5;j++)m.rect({-48.91,7.39-j*4.261,.109},X*35.14f,Y*.422,red);
 b.rect({-5.548,-25.33,.106},X*23.845,Y*31.431,M(BRICKPAVE,0xb77960));
 b.rect({-1.829,-40.011,.092},X*40.173,Y*3.842,pale);
 b.rect({0,-15.04,.101},X*33.172,Y*6.37,pale);
 // Reflecting basin and semicircular cascade
 Mesh&water=out.at(library.p,680,WATER|NOCAST|NOREFL,0,16);water.set(library);
 V q(8.89,-24.372,.161);
 water.rect(q,X*17.662,Y*14.88,M(WATERPL,0x364c35));
 for(float s:{-1.f,1.f}){
  m.box(q+X*(s*8.83),{.36,15.15,.48},rim);
  m.box(q+Y*(s*7.417),{17.984,.391,.487},rim);
 }
 for(int j=0;j<7;j++){
  float r=6.838f-.352f*j,h=.176f+j*.121f;
  V center(0,-23.927,h);
  for(int k=0;k<48;k++){
   float a=-PI*.5f+PI*k/48;
   V t=center+polar(a,r),v=center+polar(a+PI/48,r);
   m.tri(center,t,v,pale);
   m.quad(t-Z*.197,v-Z*.197,v,t,M(91,0x897857));
  }
  m.block(-7.05,center.y-r+.28,h-.15,14.21,.558,.16,pale);
 }
 m.block(-7.11,-23.596,.29,14.54,10.93,.679,M(BRICKPAVE,0xb7735c));
 m.block(-7.09,-19.45,.895,13.9,.41,.383,rim);
 for(int a:{-1,1}){
  m.block(a*16.26,-14.565,.055,9.844,5.44,1.11,red);
  m.block(a*16.26,-14.565,1.162,9.966,5.531,.115,rim);
  m.block(a*16.26,-14.565,1.267,9.173,4.766,.121,M(DIRT,0x624f32));
  for(float x:{13.1f,19.53f})m.pole({x*a,-14.96,1.26},1.212,.134,M(BARKP,0x71634d),8);
 }
 V v(22.755,-26.571,.159);
 water.rect(v,X*10.174,Y*12.681,M(WATERPL,0x284d42));
 for(int s:{-1,1}){
  m.box(v+X*(s*5.039),{.354,12.96,.553},rim);
  m.box(v+Y*(s*6.316),{10.425,.355,.538},rim);
 }
 water.reset();t.reset();
 for(int s:{-1,1}){
  hedge(out,library.at({s*6.90,25.67,1.909}),{19.42,1.988,1.055},0x7a3b33,0,.72);
  hedge(out,library.at({s*9.45,25.67,1.843}),{18.962,2.952,.689},0x51632e,0,.64);
  hedge(out,library.at({16.12*s,-14.122,1.338}),{3.836,8.954,.697},0x626c2b);
 }
 hedge(out,library.at({-2.221,-23.894,1.318}),{8.554,4.444,.898},0x495b23);
 hedge(out,library.at({-1.976,-35.286,.528}),{5.313,5.56,.859},0x516027);
}
void libraryAnnex(Parts&out,Transform g,float width,float depth,int floors,float step,u32 color,int facade=0,int sides=15){
 Trio t(out,g.p,780,249);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 float ht=floors*step+.81;
 t.set(g);
 b.block(0,0,-.145,width,depth,ht+.145f,color,31,.74);
 m.block(0,0,-.11,width+.252,depth+.28,.884,M(92,0x867e6f));
 roofline(t,{0,0,ht-.04},width+.104,depth+.128,facade==3?wroof:con,facade==3);
 for(int i=0;i<4;i++){
  if(!(sides&(1<<i)))continue;
  float w=i%2?depth:width,D=i%2?width:depth;
  t.set(g.then(Transform(polar(i*PI*.5-PI*.5,D*.5f),PI*.5f*i)));
  if(facade==1&&i%2==0){
   for(int j=-4;j<=4;j++){
    float x=3.701*j;
    ribbon(t,x,0,8.269,1.461,14.61,2);
    for(int z=4;z<16;z+=4)m.box({x,-.232,z},{1.65,.229,.281},stil);
    for(int c:{-1,1})m.box({x+c*.963f,-.088,8.01},{.483,.55,16.02},color);
   }
   if(!i){
    m.block(0,-1.993,0,17.47,4.271,.587,M(92,0x81776b));
    m.block(0,-2.067,4.014,18.911,5.169,.542,M(92,0x74716c));
    for(int a:{-1,1})m.block(8.83*a,-2.127,.354,.913,4.721,3.98,M(92,0x81776b));
    ribbon(t,0,-.342f,2.13,16.98,3.57,10);
   }
   continue;
  }
  m.block(0,-.079,ht-.53,w+.115,.33,.337,shade(color,.89));
  if(facade==3){
   int n=max(1,(int)round(w/3.918));
   for(int j=0;j<n;j++)for(int k=0;k<floors;k++){
    float x=w*((j+.5f)/n-.5f);
    pane(t,{x,0,k*step+2.32f},min(2.f,.59f*w/n),2.13,3,2,frb,0,.055,1);
    if(rn()<.24&&k>0)aircon(m,{x+.742f,-.211f,k*step+.617f});
   }
   m.block(0,-.227,ht-.175,w+.974,.658,.389,shade(wroof,.77));
  }else{
   for(int k=0;k<floors;k++){
    if(w<15&&i%2)continue;
    int n=max(1,int(w/24.f));
    for(int j=0;j<n;j++){
     float x=w*((j+.5f)/n-.5f);
     ribbon(t,x,0,k*step+.55+step*.511,w/n-1.912,step*.462,max(2,int(w/n/1.439)),false,facade==2?frg:frb);
    }
   }
  }
 }
 if(facade==0&&width>=12){
  t.set(g);
  for(int j=0;j<int(width/2.68);j++)plantroom(m,d,{-width*.5f+1.35f+j*2.51,depth*.28,ht+.093f});
 }
 t.reset();
}
void annexes(Parts&out){
 libraryAnnex(out,Transform(V{-270.37,489.65},PI*.5f),96.33,24.79,5,4.069,warm);
 libraryAnnex(out,Transform(V{-232.09,451.69}),94.12,19.31,5,4.031,warm);
 libraryAnnex(out,Transform(V{-190.58,460.637f},PI*.5f),36.25,10.62,4,4.075,cool,1);
 libraryAnnex(out,Transform(V{-217.78,469.593}),10.72,18.113,4,4.276,warm);
 for(int j:{-1,1}){
  libraryAnnex(out,Transform(V{-218.135f+43.98f*j,429.28f}),22.47,11.29,4,3.884,M(TILE,0xc7b6a0),3);
  libraryAnnex(out,Transform(V{-218.031f+21.91f*j,432.921f}),20.972,10.7,4,3.877,M(TILE,0xcab399),3);
 }
 libraryAnnex(out,Transform(V{-218.399f,426.613f}),23.05,16.85,4,4.218,M(TILE,0xc3b59c),3);
 // West service wing and rounded link
 Trio t(out,{-246,466});auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 cut=M(94,0xc6af90);
 for(float y:{450.f,531.f}){
  b.block(-271,y,20.87,19.56,12.17,4.92,warm);
  roofline(t,{-271,y,25.709},19.52,12.32,con,false);
 }
 b.block(-269.1,453.27,.21,19.38,8,24.1,warm);
 t.set(Transform(V{-258.474,453.4,0},PI*.5));
 ribbon(t,0,-.29,12.35,8.45,23.267,5);
 for(int l=0;l<11;l++){
  V a(l%2?3.843f:-3.843f,-.656,1.012+l*2.056);
  V v=a*-1.f;v.y=a.y;v.z=a.z+1.955f;
  d.beam(a,v,.06,.33,frw);d.beam(a+Z*.963,v+Z*.963,.052,.058,frw);
  for(int k=0;k<11;k++)d.pole(mixv(a,v,k/11.f),.915,.021,frw,6);
 }
 t.reset();
 V p(-243.1,461.571);
 for(int k=0;k<27;k++){
  float a=k*PI/27,beta=(k+1)*PI/27;
  V v=p+polar(a,12.8),u=p+polar(beta,12.8);
  for(int j=0;j<5;j++){
   float z=j*4.03;
   b.quad(v+Z*z,u+Z*z,u+Z*(z+1.45),v+Z*(z+1.45),warm);
   b.quad(v+Z*(z+1.45),u+Z*(z+1.45),u+Z*(z+3.24),v+Z*(z+3.24),glass(2));
   b.quad(v+Z*(z+3.24),u+Z*(z+3.24),u+Z*(z+4.08),v+Z*(z+4.08),warm);
   m.pole(v+Z*(z+1.44),1.81,.057,frb,7);
  }
  b.tri(p+Z*20.224,v+Z*20.224,u+Z*20.224,con);
  m.beam(v+Z*20.423,u+Z*20.423,.222,.399,cut);
 }
 for(int i=0;i<6;i++)plantroom(m,d,{-249.92+i*2.681,467.76,20.219});
 // Yifu building to the north
 libraryAnnex(out,Transform(V{-183.28,605.96}),68.3,18.878,6,3.881,cool,2);
 libraryAnnex(out,Transform(V{-181.96,655.92}),71.074,18.57,11,3.934,cool,2);
 libraryAnnex(out,Transform(V{-155.535,630.79},PI*.5f),33.06,12.36,8,3.987,cool,2);
 libraryAnnex(out,Transform(V{-173.81,621.205}),23.226,12.07,5,3.885,cool,2);
 libraryAnnex(out,Transform(V{-201.6,636.762}),31.387,19.514,5,3.949,cool,2);
 for(float x:{-210.f,-152.6f})m.block(x,607,.032,8.776,20.13,27.34,M(PANEL,0xdfded8));
}
int main(){Pack p("library");Parts out(p);libFront(out);libCourt(out);annexes(out);}
