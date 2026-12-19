#include "architecture.hpp"
// North from Yujia Road. Footprints are in the same local map as land.txt.
// Above-ground massing checked against DJI_0741, BV1bR4 and field views.
// The recessed windows are rhythm and depth cues, not a measured facade survey.
const u32 lime=M(PLASTER,0xe0dac8),whitewash=M(PLASTER,0xe4e3d8),frame=M(PAINT,0xd6d6cd),
   gray=M(CONCRETE,0x99978d),blue=M(GLASSBLUE,0x324955),teal=M(METAL,0x397473),
   brick=M(BRICK,0xbc745d),red=M(BRICK,0xb46d55),shadow=M(WALL,0x564e43),
   darkroof=M(ROOF,0x404843),rim=M(METAL,0x6e7471);
void dorm(Parts&o,float px,float py,float w,float rot,int style){
 Trio t(o,{px,py},660,284);t.set(Transform({px,py},deg*rot));Mesh &b=t.b,&m=t.m,&d=t.d;
 float dep=17.19,H=19.45;int count=round(w/3.59);float bay=(w-2)/count;
 u32 wall=style==0?lime:whitewash;
 b.block(0,0,-.16,w,dep,H+.16,wall,63,.64);
 b.block(0,0,H,w+.9,dep+.83,.31,frame);
 for(int j:{-1,1}){
  float y=j*dep*.5,x=j*w*.5;
  b.block(0,y-.01*j,.04,w+.07,.11,.82,gray);
  m.block(0,y+.093*j,H-.61,w+.29,.23,.18,whitewash);
  for(int i=0;i<count;i++){
   float a=-w*.5+1+bay*(i+.5);
   bool stair=(i==count/2 || (i==count-2&&count>14));
   if(stair){
    b.block(a,y+j*.18,.05,bay*.72,.81,H+.34,frame);
    b.block(a,y+j*.59,1.41,bay*.55,.052,H-2,M(GLASSGREEN,0x496f70));
    for(int k=1;k<12;k++)m.block(a,y+j*.646,k*1.52,bay*.56,.087,.12,frame);
    continue;
   }
   for(int k=0;k<6;k++){
    float z=k*3.19+.92;
    u32 g=shade(blue,rr(.79,1.22));
    m.block(a,y,z,bay*.76,.122,1.88,g);
    if(!style && j==-1 || style==2){
     m.block(a,y+j*.34,z-.08,bay*.87,.71,.14,gray);
     m.block(a,y+j*.669,z+.014,bay*.86,.109,.548,frame);
     d.block(a,y+j*.702,z+.671,bay*.83,.073,.065,frb);
     for(int l=0;l<6;l++)d.block(a+(l-2.5)*bay*.135,y+j*.706,z+.56,.037,.038,.224,frg);
    }else{
     m.block(a,y,z-.137,bay*.82,.313,.146,frame);
     if(k==5&&i%2==0)m.block(a,y,z+1.89,bay*.932,.168,.696,teal);
    }
    for(int l:{-1,1})d.block(a+l*.419,y+j*.057,z,.065,.089,1.902,frame);
    d.block(a,y+j*.062,z+1.357,bay*.76,.092,.092,frame);
    if((k+i)%5!=0)d.block(a+bay*.41,y+j*.16,z+.268,.657,.409,.516,M(METAL,0xb7b4a8));
   }
  }
  for(int k=0;k<6;k++){
   for(int l=-1;l<=1;l++){
    float z=k*3.19+.978,y1=l*5.1;
    m.block(x,y1,z,.143,l==0?1.14:2.02,1.794,shade(blue,rr(.72,1.29)));
    d.block(x+j*.073,y1,z,.125,.113,1.836,whitewash);
    d.block(x+j*.08,y1,z+1.31,.094,l==0?1.21:2.13,.09,whitewash);
    m.block(x,y1,z-.107,.425,l==0?1.28:2.19,.131,whitewash);
   }
  }
  if(style==1)b.block(x,0,1.2,.129,3.6,H-1.38,M(PLASTER,0xd5d3c9));
 }
 // Hipped roof, narrow vents and projecting stair core. Green panels face the river.
 if(style!=1){
  float x=w*.5+.44,y=dep*.5+.46,z=H+.27,rise=3.042;
  for(int j:{-1,1}){
   V a(-x,y*j,z),c(x,y*j,z),l(-x+7.8,0,z+rise),r(x-7.8,0,z+rise);
   b.quad(a,c,r,l,darkroof);
   b.tri({x*j,-y,z},{x*j,y,z},j>0?r:l,darkroof);
   m.beam({x*j,-y,z},j>0?r:l,.174,.147,rim);
   m.beam({x*j,y,z},j>0?r:l,.172,.151,rim);
   for(int k=-1;k<=1;k++){
    float a=k*(w-21)*.395;
    m.block(a,j*5.71,H+.71,2.077,1.41,1.64,whitewash);
    m.block(a,j*6.412,H+1.399,1.48,.184,.817,blue);
    m.block(a,j*5.71,H+2.33,2.417,1.838,.195,darkroof);
   }
  }
  m.block(0,0,z+rise-.03,2*x-15.3,.229,.173,rim);
 }else{
  b.block(0,0,H+.295,w-.141,dep-.121,.165,gray);
  for(float j:{-.27f,.27f})b.block(j*w,1.311,H+.41,3.57,4.11,2.35,whitewash);
  for(int i=0;i<8;i++)m.block((i-3.5)*3.38,-3.86,H+.44,3.08,2.24,.63,blue);
 }
 t.reset();
}
void dining(Parts&o){
 Trio t(o,{1698,901},600,215);t.set(Transform({1698,901},-.59*deg));Mesh &b=t.b,&m=t.m,&d=t.d;
 b.block(0,1.74,-.11,55.48,51.96,9.418,whitewash);
 b.block(4,-25.68,0,34.82,5.52,9.576,whitewash);
 b.block(0,1.754,9.22,56.81,53.33,.67,frame);
 b.block(0,1.754,9.87,55.27,52.34,.13,gray);
 b.block(4,-25.68,9.51,36.22,6.306,.647,frame);
 for(int k=0;k<4;k++){
  V a=polar(PI*.5*k),n=cross(a,Z);bool west=k==3;
  V p=n*(k==0?28.43:27.74);
  float w=k==0?34.82:50.11;
  if(k==0)p+=X*4;
  if(k==1||west)p+=Y*1.75;
  int count=k==0?6:9;
  for(int j:{0,1}){
   V c=p+Z*(2.511+j*4.28);
   m.obox(c,a*w,n*.236,Z*3.47,blue);
   m.obox(c+Z*1.742,a*(w+1.2),n*.956,Z*.39,frame);
   for(int i=0;i<=count;i++){
    V x=c+a*((float(i)/count-.5)*w);
    b.obox(x+n*.2,a*.69,n*.95,Z*4.31,whitewash);
    if(i==count)continue;
    for(int l=1;l<=4;l++)d.obox(x+a*(w/count*l*.2)+n*.121,a*.094,n*.105,Z*3.55,frg);
    d.obox(x+a*(w/count*.5)+n*.104+Z*.87,a*(w/count),n*.114,Z*.136,frg);
   }
  }
 }
 b.block(0,-28.996,4.12,17.46,3.228,.38,whitewash);
 // Photograph shows the darker centre and narrow steel framing on the flat roof.
 for(int k=0;k<11;k++){
  V p(-21.22+k*3.71,1.07,10.11);
  m.obox(p+Z*.449,X*3.14,Y*32.28,Z*.447,shade(blue,rr(.84,1.2)));
  for(int j:{-1,1})m.beam(p+X*j*1.663-Y*16.41,p+X*j*1.663+Y*16.41,.184,.713,frg);
 }
 for(int k=0;k<4;k++)m.block(20-k*8.08,21.5,9.99,5.21,4.77,2.331,whitewash);
 t.reset();
}
void school(Parts&o){
 // The main volume is set back from the canal and turns 8 degrees with the field.
 Trio t(o,{1347,1187},940,465);t.set(Transform({1329,1086},-8.23f*deg));auto&b=t.b;auto&m=t.m;auto&d=t.d;
 auto bar=[&](float x,float y,float w,float dep,int n,bool band=false,bool across=false){
  float H=n*3.88+.89;
  b.block(x,y,-.1,w,dep,H+.1,brick,63,.64);
  b.block(x,y,H,w+.92,dep+.914,.47,whitewash);
  b.block(x,y,H+.463,w-1.08,dep-1.08,.075,gray);
  for(int j:{-1,1})for(int side=0;side<=1;side++){
   V a=side?Y:X,v=side?X:Y;
   float D=side?w:dep,W=side?dep:w;
   V p=V(x,y)+v*(j*D*.5);
   bool ribbon=band&&(across==side);
   int count=round((W-2.4)/3.66);
   if(count<1)continue;
   float spread=(W-2.4)/count;
   for(int k=0;k<n;k++){
    V l=p+Z*(2.1+k*3.88);
    if(ribbon){
     m.obox(l,a*(W-3.96),v*.184,Z*2.338,blue);
     m.obox(l-Z*1.22,a*(W-3.83),v*.49,Z*.161,whitewash);
     m.obox(l+Z*1.087,a*(W-3.71),v*.49,Z*.166,frame);
    }
    for(int i=0;i<count;i++){
     V g=l+a*((i+.5-count*.5)*spread);
     if(!ribbon){
      for(int b:{-1,1})m.obox(g+a*(b*.711),a*1.159,v*.147,Z*1.996,shade(blue,.77+.47*rn()));
     }else{
      m.obox(g,a*.185,v*.268,Z*2.39,frg);
      d.obox(g-Z*.318,a*spread,v*.21,Z*.117,frg);
     }
    }
   }
  }
 };
 bar(0,.1,142.3,14.1,6,true);
 bar(2,0,12.22,21,7,true);
 for(int i:{-1,1}){
  b.block(2+i*5.72,-10.418,0,.92,.79,28.28,red);
  b.block(65*i,-7.18,0,3.81,2.21,24.38,red);
 }
 bar(-30,32,60.1,5.78,5);bar(-50,54,19.4,39,5,true,true);bar(-27.1,68.23,31.36,10.44,5);
 bar(53.5,28.7,36.7,19.16,5);bar(67,51,9.12,26.3,5);
 bar(41.9,76.59,59.4,28.05,5,true);bar(-12.1,107,16.12,72.1,5,true,true);
 bar(-39,147,51.9,11.87,5);bar(-52.4,169.8,25.17,33.79,5);
 bar(-19.9,182.9,35.11,10.71,5);bar(40.71,140.92,63.27,28.7,5,true);bar(-.6,144.2,20,8,5);
 bar(38.6,199.78,44.73,31.68,4);
 // Narrow clock tower by the entrance. Open canopy, square pale surround.
 b.block(-5.1,100,0,7.6,8.41,30.45,red);
 b.block(-5.1,100,30.4,7.74,8.57,5.19,whitewash);
 for(int j:{0,1,2,3}){
  V a=polar(j*PI/2);
  V c=V(-5.1,100,33)+a*(j%2?4.33:3.92);
  m.tube(c,c+a*.128,1.95,rim,24);m.tube(c+a*.13,c+a*.163,1.74,whitewash,24);
  m.block(-5.1+3.55*(j%2?1:-1),100+3.8*(j/2?1:-1),35.5,.36,.38,3.59,frg);
 }
 b.block(-5.1,100,38.96,10.28,11.327,.537,gray);
 t.reset();
 // The oval ground and the white air hall behind it are separate structures.
 t.set(Transform({1494,1164,.085},-8.4*deg));
 b.rect(O,X*80.63,Y*127.7,M(SPORT,0x46754a));
 auto track=M(SPORT,0x3d7b9e);
 for(int j:{-1,1}){
  b.rect(X*j*36.111+Z*.015,X*7.5,Y*49.73,track);
  m.rect(X*j*28.21+Z*.01,X*.149,Y*84,frame);
  m.rect(Y*j*42+Z*.01,X*56.42,Y*.149,frame);
  for(int k=-36;k<36;k++){
   V a=polar(k*PI/72).perp()*j,z=polar((k+1)*PI/72).perp()*j,p=Y*24.865*j+Z*.015;
   b.quad(p+a*32.36,p+a*39.86,p+z*39.86,p+z*32.36,track);
   for(int g=0;g<7;g++)m.beam(p+a*(32.4+g*1.22)+Z*.021,p+z*(32.4+g*1.22)+Z*.021,.091,.031,frame);
  }
  for(int k=0;k<7;k++)m.rect(X*j*(32.4+k*1.22)+Z*.041,X*.105,Y*49.77,frame);
  for(int s:{-1,1}){
   V p(42.4*j,46.33*s,.13);
   b.pole(p,22.24,.181,gray);b.box(p+Z*22.21,{.562,3.64,2.17},frg);
   for(int r=0;r<3;r++)for(int l=0;l<5;l++)m.box(p-X*j*.33+Z*(21.518+r*.69)+Y*(l-2)*.728,{.277,.597,.493},frame);
  }
 }
 m.ring(Z*.034,X,Y,8.633,.104,frame,40);
 t.set(Transform({1539,1266.67,.15},-7.7*deg));
 b.block(0,0,-.218,46.974,32.196,2.66,brick);
 b.orb({0,0,2.39},{23.61,16.21,14.08},M(CLOTH,0xe9e9e3),72,32);
 t.reset();
}
void westbank(Parts&o){
 // Low path and open ground in place of the obsolete angular structure by the arch.
 Mesh&b=o.at({1488,979},1600);Mesh&m=o.at({1488,979},847);
 u32 soil=M(DIRT,0xa59268),pale=M(PAVE,0xbcb4a6),curb=M(CONCRETE,0xc3bfb1),grass=M(GRASS,0x76783f);
 // Former paved area next to the junction. Use December aerial, not the
 // temporary marked-up site ground in earlier northbound videos.
 b.rect({1426,988,.014},X*117,Y*71,grass);
 V along=unit(V(1,-.088)),back=along.perp(),c(1498.76,907.63,.05);
 u32 yard=M(CONCRETE,0x989489),faded=M(PAINT,0xcac2a4);
 b.obox(c,along*134.2,back*69.341,Z*.047,yard);
 for(int side:{-1,1}){
  b.obox(c+along*(66.93*side)+Z*.081,along*.291,back*69.017,Z*.19,curb);
  m.beam(c+along*(64.311*side)+back*33+Z*.038,c+along*(64.311*side)-back*33+Z*.038,.135,.009,faded);
 }
 for(int k=-15;k<=15;k++){
  V p=c+along*(k*4.016)+Z*.038;
  for(int side:{1,-1}){
   m.obox(p+back*(side*25.24),back*9.177,along*.115,Z*.011,faded);
   if(k%6!=0)m.obox(p+back*(side*20.617),along*4.014,back*.118,Z*.014,faded);
  }
  if(k%2==0)m.obox(p+back*1.075,along*.139,back*6.73,Z*.011,M(PAINT,0xbeb89f));
 }
 V plot(1387.761,921.63,.022);
 b.obox(plot,along*79.91,back*62.049,Z*.034,M(DIRT,0xa18d68));
 for(int k=0;k<9;k++){
  V p=plot+back*rr(-22,26.2)+along*rr(-27.5,30);
  m.orb(p,{rr(2.45,3.44),rr(2.32,3.86),rr(.064,.19)},M(DIRT,choose({0x937d5b,0x9e9276,0xb8ab88,0xaca482})),13,6);
 }
 auto way=[&](vector<V> pts,float w,u32 mat){
  for(int k=1;k<(int)pts.size();k++){
   V p=pts[k-1]+Z*.057,r=pts[k]+Z*.057,l=unit(r-p).perp();
   b.beam(p,r,w,.047,mat);b.pole(r-Z*.019,.042,w*.5,mat,18);
   for(int s:{-1,1})m.beam(p+l*s*w*.5+Z*.051,r+l*s*w*.5+Z*.051,.16,.178,curb);
  }
 };
 way({{1347,955},{1404,957},{1455,959},{1473,965},{1489,984},{1491,1011},{1499,1026},{1540,1031},{1574,1027}},4.1,pale);
 way({{1426,885},{1428,947},{1420,973},{1419,1003},{1427,1022},{1450,1024},{1489,1022}},3.87,soil);
 way({{1345,1013},{1355,1019},{1396,1024},{1431,1022}},3.68,pale);
 way({{1555,1049},{1541,1108},{1549,1148},{1561,1177},{1578,1204},{1609,1233}},3.57,pale);
 for(int i=0;i<52;i++){
  V p(rr(1351,1420),rr(896,939),.049);
  if(fmodf(p.y-888,16)<4.2||fmodf(p.y-888,16)>11.54)continue;
  m.orb(p,{rr(.41,1.98),rr(.54,1.71),rr(.11,.21)},shade(soil,rr(.75,1.09)),6,4);
 }
}
int main(){
 Pack file("bankbuildings");Parts out(file);
 dining(out);
 dorm(out,1707.5,948.1,50.85,-1.3,0);dorm(out,1713.4,985.9,41.13,-.78,1);
 dorm(out,1741.1,1062.9,51.75,-1.86,1);dorm(out,1744.9,1105,43.75,-1.13,0);
 dorm(out,1779.3,1022.9,51.12,-.25,2);dorm(out,1777.9,984.8,52.06,-.60,2);
 dorm(out,1813.6,1103.4,71.11,-1.79,0);dorm(out,1818.6,1064.3,67.5,-1.69,0);
 dorm(out,1793.2,946.5,79.67,-.97,2);
 school(out);westbank(out);
}
