// The lower carriageway, the two crossings and the junction by East 9.
// BV1du5j63Epa 4:28-5:02 (eastbound, 2026-05-10), BV1xki1YBECE 2:06-2:49
// (westbound, 2024-12-07), BV1JF1vzFE4g 0:15-0:20 (2026-12-01), an autumn photograph.
// x increases east. Negative Y is the side with East 9 A, the lawn and the lake.
namespace Eastbound {
u32 w=M(PAINT,0xeeeede),blue=M(PAINT,0x165092),steel=M(METAL,0x8c9294);
u32 sand=M(PAVE,0xbab4a3),asph=M(ASPH,0x575451),grass=M(GRASS,0x808c43);
float smoothstep(float a,float b,float x){float t=sat((x-a)/(b-a));return t*t*(3-2*t);}
float divider(float x,int j){
  // Full-width bays at the eastern end. Narrower shoulders meet the bridge.
  return mixf(mixf(j==1?4.61f:4.14f,4.13f,smoothstep(1160,1244,x)),4.07f,smoothstep(1566,1597,x));
}
float planted(float x,int j){return 2.14f*smoothstep(j<0?1245:1221,j<0?1253:1238,x)*(1-smoothstep(1587,1597,x));}
float edgeEnd(float x,int j){return 2.11f+planted(x,j)+.99f*smoothstep(1156,1191,x)+.85f*smoothstep(1241,1254,x)-.435f*smoothstep(1577,1597,x);}
void fixture(Mesh&m,V c,V dir,float ht){
 V head=c+Z*ht;
 m.frustum(c,head,.106,.059,w,9);
 m.pole(c,.47,.141,w,10);
 V last=head;
 for(int i=1;i<=9;i++){
  float a=i*1.408f/9;
  V next=head+dir*(1.441f*(1-cosf(a)))+Z*(1.57f*sinf(a));
  m.tube(last,next,.051,w,7);last=next;
 }
 V tip=last+dir*1.096+Z*.164;
 m.tube(last,tip,.047,w,7);
 m.tube(head-Z*.103,tip-dir*.69,.021,w,6);
 m.orb(tip,{.536,.188,.094},M(ENAMEL,0xbcbab1),12,6,dir,dir.perp(),Z);
 m.orb(tip-Z*.066,{.433,.17,.041},M(PLASTER,0xefeee7),11,5,dir,dir.perp(),Z);
}
void walkSign(Mesh&m,V p,V dir){
 V h=unit(cross(dir,Z)),c=p+Z*2.42;
 m.pole(p,2.691,.036,w);m.obox(c,h*.742,dir*.07,Z*.742,w);
 c-=dir*.041;
 m.obox(c,h*.693,dir*.038,Z*.692,blue);
 c-=dir*.023;
 m.tri(c-Z*.241-h*.303,c-Z*.241+h*.303,c+Z*.284,w);
 c-=dir*.014;
 m.tube(c+Z*.087,c+Z*.087-dir*.021,.044,ink,9);
 for(int side:{-1,1}){
  m.beam(c-Z*.058,c-Z*.195+h*.075*side,.028,.031,ink,dir);
  m.beam(c+Z*.016,c-Z*.063+h*.081*side,.02,.028,ink,dir);
 }
 m.beam(c-Z*.063,c+Z*.04,.043,.025,ink,dir);
}
void cameraArm(Mesh&m,V p,V dir,float span,float h){
 V lat=dir.perp();m.pole(p,h+.24,.095,w,11);m.pole(p,.741,.127,M(PAINT,0x425365));
 V pt=p+Z*h;
 m.beam(pt,pt+dir*span,.144,.117,w);
 m.obox(p+Z*2.567,dir*.281,lat*.324,Z*.785,M(PANEL,0xc6c6c4));
 for(int i=0;i<(span>4?3:1);i++){
  V u=pt+dir*(span-.33f-i*1.139);
  if(span>4){
   m.pole(u,.205,.037,steel,6);
   m.obox(u+Z*.267,lat*.324,dir*.164,Z*.169,w);
   m.obox(u+Z*.267-lat*.16,lat*.038,dir*.141,Z*.118,ink);
  }else{
   m.pole(u-Z*.321,.32,.027,w,6);
   m.orb(u-Z*.342,{.112,.112,.129},ink,9,6);
   m.orb(u-Z*.289,{.123,.122,.099},w,9,6);
  }
 }
}
void limitSign(Mesh&m,V p,V dir){
 V h=unit(cross(dir,Z)),c=p+Z*3.066;
 m.pole(p,3.49,.047,w);
 m.obox(c,h*.81,dir*.078,Z*1.19,w);
 c-=dir*.046;
 m.obox(c,h*.77,dir*.018,Z*1.144,blue);c-=dir*.017;
 m.tube(c,c-dir*.018,.34,w,30);
 c-=dir*.025;m.ring(c,h,Z,.314,.036,red,34,6);
 lettering(m,"speed30",c-dir*.012,.388,.274,.006,ink,h,Z);
}
void bikeMark(Mesh&m,V p,V u,V v){
 for(float q:{-.533f,.533f})m.ring(p+u*q,u,v,.302,.029,paint,17,4);
 V l=p-u*.52,middle=p+v*.527-u*.193,r=p+u*.536,k=p+u*.246+v*.465;
 m.beam(l,p+u*.118,.068,.017,paint);
 m.beam(l,middle,.067,.016,paint);m.beam(middle,p+u*.118,.061,.017,paint);
 m.beam(p+u*.118,k,.061,.016,paint);m.beam(k,r,.062,.016,paint);
 m.beam(middle,k,.061,.016,paint);
 m.beam(k+v*.018,k+v*.211-u*.09,.064,.017,paint);
}
void side(Parts&o,Mesh&base,Mesh&m,V a,V b,int j,float e,float h){
 V t=Y*j,A=a+t*e,B=b+t*h,dir=unit((b-a).xy()),fw=dir*(-j);
 float x=.5f*(a.x+b.x),ea=edgeEnd(a.x,j),eb=edgeEnd(b.x,j);
 V a1=A+t*planted(a.x,j),b1=B+t*planted(b.x,j);
 bool join=j<0&&x>1470.1&&x<1485.21;
 if(!join){
  // Planting strip between the kerb and the pedestrian path, with a footpath of its own.
  V pa=A+t*ea,pb=B+t*eb;
  base.quad(a1+Z*.132,b1+Z*.132,pb+Z*.132,pa+Z*.132,x>1485.17&&j<0&&x<1594.51?M(ASPHRED,0x895651):sand);
  if(x>1220&&x<1597){
   bool access=(x>1240&&x<1248)||(x>1464.71&&x<1493.91)||x>1593.73||(j>0&&x>1329.01&&x<1338.01);
   base.quad(A+Z*.133,B+Z*.133,b1+Z*.133,a1+Z*.133,access?sand:grass);
   if(!access)m.beam(a1+Z*.155,b1+Z*.155,.108,.059,pale);
  }
  m.beam(A+Z*.083,B+Z*.083,.173,.174,pale);
  if(j==1||x<1240.0||x>1246.88)m.beam(pa+Z*.126,pb+Z*.126,.143,.142,pale);
  if(x<1255 || j>0 || x>1594.51)m.beam(a1+t*1.173+Z*.14,b1+t*1.173+Z*.14,.316,.022,M(PAVE,0xc1ab79));
  if(x>(j<0?1246.88f:1244.f)&&x<1596.18f){
   float u=j<0?4.22:2.91;
   auto edgeHeight=[&](float xx){return j<0?.186f+.29f*smoothstep(1251,1288,xx)*(1-smoothstep(1345,1408,xx)):.133f;};
   V qa=pa.height(edgeHeight(a.x))+t*u,qb=pb.height(edgeHeight(b.x))+t*u;
   base.quad(pa+Z*.124,pb+Z*.124,qb,qa,grass);
   base.quad(qa,qb,qb.height(-.021f)+t*1.72,qa.height(-.021f)+t*1.72,grass);
  }
  if((int)floorf((a.x-1189-j*4)/25)!=(int)floorf((b.x-1189-j*4)/25)&&x>1177&&x<1584&&!(j<0&&x>1225&&x<1240)&&fabsf(x-1242)>5&&fabsf(x-1478)>16)
    fixture(m,A+t*(x>1248?.894:2.56)+Z*.14,-t,7.28);
  if((int)floorf(a.x/14)!=(int)floorf(b.x/14)&&x>1168){
   V c=A-t*.294+Z*.023;
   m.obox(c,dir*.848,t*.351,Z*.024,steel);
   for(int k=-5;k<=5;k++)m.obox(c+dir*(k*.071)+Z*.014,dir*.042,t*.271,Z*.008,ink);
  }
 }
 // A single pair of U-rails continues between the vehicle and cycle lanes.
 V f=a+t*divider(a.x,j),g=b+t*divider(b.x,j);
 bool opening=(x>1196.28&&x<1201.81)||(x>1239.7&&x<1248.56)||(x>1462.74&&x<1493.7);
 if(!opening){
  m.beam(f+Z*.017,g+Z*.017,.131,.021,paint);
  m.beam(f+Z*.123,g+Z*.123,.055,.042,w);
  if(int(a.x/2.9)!=int(b.x/2.9)){
   m.obox(f+Z*.052,dir*.248,t*.512,Z*.106,M(PAINT,0xe3a637));
   m.obox(f+Z*.333,dir*.061,t*.071,Z*.631,w);
   m.obox(f+Z*.54,dir*.068,t*.082,Z*.146,M(PAINT,0xa0a9a4));
  }
  for(int k=0;k<4;k++){
   V c=mixv(f,g,(k+.5f)*.25f)+Z*.566f;
   for(float side:{-1.f,1.f})m.obox(c+dir*(side*.109f)-Z*.226,dir*.027,t*.027,Z*.466,w);
   m.ring(c,dir,Z,.109f,.014f,w,6,4,0,PI);
  }
 }
 auto at=[&](float q){return a.x<=q&&q<b.x;};
 if((j==-1&&(at(1248.49)||at(1493.9)))||(j==1&&(at(1239.71)||at(1462.48))))marker(m,f,fw);
 if((j==-1&&(at(1239.91)||at(1462.89)))||(j==1&&(at(1248.39)||at(1493.41)))){
  m.frustum(f,f+Z*.738,.314,.256,lemon,13);
  for(int k=0;k<16;k++)for(int l=0;l<3;l++){
   auto z=[&](int h,int y){float v=h*tau/16;return f+polar(v,.313f-y*.011f)+Z*(.144f+.152f*y);};
   m.quad(z(k,l),z(k+1,l),z(k+1,l+1),z(k,l+1),(l+k)%2?red:w);
  }
 }
 if((at(1194.96)&&j<0)||(at(1202.58)&&j>0)||(at(1250.71)&&j<0)||(at(1237.51)&&j>0))walkSign(m,A+t*.686+Z*.142,fw);
 if((at(1436.59)&&j<0)||(at(1520.17)&&j>0))cameraArm(m,A+t*.717+Z*.142,-t,8.273,6.414);

 if(j<0&&(at(1249.4)||at(1460.6)))limitSign(m,A+t*1.226+Z*.141,fw);
 if(at(j<0?1254.6:1233.4)||at(j<0?1498.2:1457.4)){
  for(int k=0;k<2;k++)bikeMark(m,a+t*(5.98+2.717*k)+Z*.027,fw,t);
 }
}
}
