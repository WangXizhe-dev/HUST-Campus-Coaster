#include "scenery.hpp"
#include "cityids.hpp"
#include "office.hpp"
#include "facultyhomes.hpp"
void land(Parts &out,Shape &g){
 V p=g.mid;
 u32 color=M(GRASS,0x74813f);
 if(p.y< -130||p.x>2000)color=M(GRASS,0x77734e);
 g.floor(out.at(p,9000,TERRAIN|NOCAST,0,240),-.037f,color);
}
void lake(Parts&out,Shape&g,long k){
 u32 color=M(WATERPL, k==98831402?0x2d6570:k==103495730?0x2b594e:0x30575a);
 Mesh&m=out.at(g.mid,4200,WATER|NOCAST|NOREFL,0,16);
 if(k==944515200){g.floor(m,-3.96f,M(WATERPL,0x23575a));return;}
 g.floor(m,-.28f,color);
 bool paved=k==98831402||k==103495757||k==103495730||k==102161670;
 float height=paved?.11f:.041f;
 g.edges([&](V a,V b,int ring){
  V mid=(a+b)*.5f,u=unit(b-a),r=cross(u,Z);
  Mesh &s=out.at(mid,2600);Mesh&hi=out.at(mid,210);
  u32 face=M(CONCRETE,0x787263);
  if(k==98831402&&(ring>0||mid.x>1347&&mid.y>715||mid.x>1396&&mid.y<620)){
   s.quad(a-Z*.71,b-Z*.71,b,a,M(WALL,0x5e533e));
   s.beam(a-Z*.056-u*.18,b-Z*.056+u*.18,.74,.176,M(TURF,0x809142));
   for(float j=0;j<dist(a,b);j+=rr(.59,1.65)){
    V pt=a+u*j+Z*.08;
    hi.orb(pt-Z*.136,{rr(.51,1.1),rr(.29,.8),rr(.16,.41)},M(WALL,choose({0x5f614b,0x787765,0x8d8569})),8,4,r,u,Z);
    for(int z=0;z<9;z++){
     V c=pt+polar(rr(0,tau),rr(.14,.71))-.17*Z;
     V l=polar(rr(0,tau),.067);
     hi.tri(c-l,c+l,c+Z*rr(.17,.52)+l*2,M(TURF,choose({0x977832,0xae965d,0x897c3d,0x5c752b})));
    }
   }
   return;
  }
  s.quad(a-Z*.66,b-Z*.66,b+Z*height,a+Z*height,face);
  s.beam(a-u*.10f,b+u*.10f,paved?.79f:.42f,height*2.35f,M(SLAB,0xb7af97));
  if(k==98831402&&ring==0&&mid.x<1415){
   s.beam(a+r*1.73f-u*.56f,b+r*1.73f+u*.56f,3.83f,.141f,M(STONES,0xd2c7af));
   s.beam(a+r*3.47f-u*.31f,b+r*3.47f+u*.31f,.155f,.251f,M(SLAB,0xb0a792));
   for(float h:{-.043f,-.19f})s.beam(a-r*(.57f-h*2)-u*.11,b-r*(.57f-h*2)+u*.11,.48f,.075f,M(STONES,0xbfb49e));
   if(false){
    V start=a+r*.52f,end=b+r*.52f;
    s.tube(start+Z*.96,end+Z*.96,.037,M(STEEL,0xbeae91),8);
    for(float h:{.27f,.46f,.65f,.82f})hi.tube(start+Z*h,end+Z*h,.011,signMat,5);
    int n=ceilf(dist(a,b)/2.55f);
    for(int j=0;j<n;j++)s.pole(mixv(start,end,j/(float)n),.96,.044,signMat,8);
   }
  }else if(!paved||k==103495730||k==103495757){
   for(float w=0;w<dist(a,b);w+=rr(.5,2)){
    V p=a+u*w-r*rr(-.04,.74)-Z*.08;
    hi.orb(p,{rr(.37,.99),rr(.25,.68),rr(.21,.54)},M(WALL,choose({0x74746b,0x93907b,0x6a6e5c,0x776b5e})),7,4,r,u,Z);
   }
  }
 });
}
void road(Parts&out,istream&f,long id){
 int type,num;float width;f>>type>>width>>num;
 vector<V>pts(num);for(V &p:pts)f>>p.x>>p.y;
 if(id==104351014||id==98831415||id==1483567255||id==1483567257||id==1483567260||(id>=1228689183&&id<=1228689185)||id==1228820957||id==1228820970||id==944515202||id==1483567144||id==1483567158||id==1483567173)return;
 if(mappedRoad(id)||id==103495762||id==838111741||id==1030022057)return;
 if(id==1012527761||id==1228820956||id==1483567151||id==1483567154||id==1023972060||id==1012527765||id==1483567142||id==98865269||id==1012527776||id==1483567153||id==1483567146||id==97080595)return;
 bool bridge=type==5;
 float height=bridge?17.2f:0;
 if(id==492711261||id==492711262)height=9.7f;
 if(id==456199535||id==456199549||id==607689466||id==1337362138)height=10.42f;
 for(int i=0;i+1<num;i++){
  V a=pts[i],b=pts[i+1];float length=len(b-a);
  if(length<.1)continue;
  if(id==655063741&&(a.x+b.x)*.5f>500.f){
   auto&alt=out.at((a+b)*.5f,1420);
   V tangent=unit((b-a).xy()),across=tangent.perp();
   alt.rect((a+b)*.5+Z*.017,tangent*(length+.21),across*7.67f,M(ASPH,0x5c5955));
   alt.rect((a+b)*.5+Z*.033,tangent*(length+.07),across*.107f,M(PAINT,0xe5b350));
   continue;
  }
  V u=unit(b-a),v=u.perp(),p=(a+b)*.5f;
  bool main=type==4,ave=type==3,foot=type==0,side=type>=2;
  bool central=p.x>-870&&p.x<1700&&p.y>-145&&p.y<1000;
  if(foot&&fabsf(p.x)<22&&p.y<134&&p.y>4)continue;
  if((id==988817196)||((p.y>468&&p.y<551&&p.x>-180&&p.x<-76)&&foot))continue;
  Mesh &m=out.at(p,foot?1100:3500,bridge?0:NOCAST);
  Mesh &hi=out.at(p,520);
  float ht=bridge?height:.003f+type*.0048f;
  float bump=bridge?.5f:min(width*.18f,.76f);
  u32 mat=foot?M(STONES,0xcac0a6):M(ASPH,ave?0x595858:main?0x666364:0x726f6d);
  m.rect(p+Z*ht,u*(length+2*bump),v*width,mat);
  if(bridge){
   m.beam(a+Z*(ht-.566)-u*.22,b+Z*(ht-.566)+u*.22,width,1.08,M(CONCRETE,0xb9b9af));
   for(float w=0;w<length;w+=26){
    V p=a+u*w;
    if(p.y>850&&p.y<891&&p.x>1107&&p.x<1178)continue;
    m.pole(p,ht-1,1.02,M(CONCRETE,0xb7b8aa),10);
    m.beam(p-v*4+Z*(ht-1.6f),p+v*4+Z*(ht-1.6f),2,1.31,M(CONCRETE,0xb7b8ad));
   }
  }
  if(foot)continue;
  for(int j:{-1,1}){
   V e=v*(j*width*.5f);
   float trail=main?2.36f:ave?3.f:side?1.36f:.64f;
   if(bridge){
    m.beam(a+e+Z*(height+.42),b+e+Z*(height+.42),.30f,.93f,M(CONCRETE,0xcdccc4));
    m.beam(a+e+Z*(height+1.01f),b+e+Z*(height+1.01f),.10,.14,M(PAINT,0x789492));
   }else if(central||ave){
    V c=e+j*v*trail*.5f;
    m.rect(p+c-Z*.016,u*(length+.35f),v*trail,M(STONES,0xc8beac));
    if(length>3&&side){
     kerb(hi,a+e+u*.49,b+e-u*.49,.16,.118,M(SLAB,0xb8b1a3));
     if(main||ave)kerb(hi,a+e+j*v*trail,b+e+j*v*trail,.107,.079,M(PAVE,0xacaa9b));
    }
   }
   if((main||ave||bridge)&&length>2){
    V line=e-v*(j*.44f);
    roadstrips(hi,a+line,b+line,.112,ht+.014f,M(PAINT,0xe9e5cd),9999,9999);
   }
  }
  if(main||ave||bridge){
   if(main){
    m.rect(p+Z*(ht+.009f),u*length,v*.145f,M(PAINT,0xf1c144));
    if(width>10){
     for(float j:{-1.f,1.f}){
      V c=v*j*(width*.5f-1.13f);
      hi.rect(p+c+Z*(ht+.006f),u*length,v*1.83f,M(ASPHRED,0x995548));
      roadstrips(hi,a+c-v*j*.9f,b+c-v*j*.9f,.11f,ht+.013f,M(PAINT,0xe6e1d3),6.5,3.55);
     }
    }
   }else{
    for(float j:{-1.f,1.f})roadstrips(m,a+v*(j*width/6.f),b+v*(j*width/6.f),.13f,ht+.02f,M(PAINT,0xede9dc),8,4.5);
   }
   if(length>19)for(float t=8;t<length-4;t+=main?22:34){
    V base=a+u*t;float sign=(i+int(t/18))%2?1:-1;
    base+=v*(width*.5f+(bridge?0.f:.58f))*sign+Z*ht;
    if(distRoute(base,11)>6&&central)lamp(hi,base,-sign*v,main?6.7:9.6);
   }
  }
  if(main&&length>38&&central){
   for(float off:{3.6f,length-3.6f}){
    for(float q=-width*.5f+.5f;q<width*.5f;q+=.82f)
     hi.rect(a+u*off+v*q+Z*(ht+.017),u*2.65f,v*.4f,M(PAINT,0xeee9dc));
   }
  }
 }
}
u32 colourWall(int style){
 if(style==0)return choose({0xe0d5bd,0xcec7b5,0xd7d3c7,0xdbd6c7,0xd9cbb4,0xd4cab3});
 if(style==1)return choose({0xc39c7e,0xd4c0ac,0xe0d4c2,0xce9b7d,0xc29d7c});
 if(style==2)return choose({0xd8d2c3,0xe2d7c8,0xd1cdc3,0xdfd5c7,0xcbb8a1});
 if(style==3)return choose({0x9c6a51,0xb37960,0xa66650,0xb47259,0xdec7ab,0xd2b79c});
 if(style==4)return choose({0xc59371,0xbc7c5a,0xb1674b,0xbb906e});
 if(style==7)return choose({0x82a1b5,0x8e9da7,0x7f98a9,0x627b88});
 return choose({0xc1b8aa,0xccb8a1,0xddd4c6,0xe7ded1,0xaba8a0,0xeee4d5,0xc2ccd2});
}
void building(Parts&out,Shape&g,int floors,float h,int style,long id){
 if(id>=1030950833&&id<=1030950843)return;
 if(id==1030950852||id==1030950849||id==1030950848||id==1030950847)return;
 V center=g.mid;float ds=distRoute(center);
 bool inside=ds<290,near=ds<170;
 // Taper low rise podiums south of Luoyu Rd. Large mixed-use footprints must not be extruded as one tower.
 if(id==1046876520||id==112938321||id==674170501||id==1033446498||id==112938170||id==1033446494){
  floors=id==674170501?7:id==1046876520?6:5;h=floors*4.118f+1.101f;style=id==674170501?7:6;
 }
 if(center.x< -300&&center.y<(.25*center.x+66)&&center.y> -553&&g.idx.size()>18&&floors>=10){
  floors=7;h=27.095;style=6;
 }
 if(center.y>2&&id==1023929905){floors=1;h=4.512;style=3;}
 if(id>=1047432400&&id<=1047432499&&center.y<0&&center.x<0){
  floors=min(floors,6);h=3.105f*floors+.821f;style=1;
 }
 if(id==112668993||id==112938605||id==1047432424){floors=6;h=20.41f;style=6;}
 if(id==112938601){floors=5;h=17.23f;style=6;}
 if(id==233646552){floors=12;h=44.6f;style=2;}
 if(id>=1030950833&&id<=1030950843){
  floors=id==1030950835?55:(id==1030950834||id==1030950837||id==1030950843)?17:58;
  h=floors*2.938f+2.58;style=1;
 }
 // The housing blocks behind the teaching building are not modern office towers.
 if(id==103797832){h=20.7;floors=6;style=2;}
 if(id==104126971){floors=9;h=30.3f;style=1;}
 if(id==104464198||id==104464523||id==104464758||id==104464760||id==104465095){floors=13;h=43.15f;style=1;}
 if(id==1231916853||id==1231916854){floors=7;h=23.12f;style=1;}
 bool tower=id==1231916735||id==1231916738||id==1231916739||id==1231916815||id==1231916816||id==1231916817;
 if(tower){floors=id==1231916739?26:id==1231916735?28:32;h=floors*3.04f+.7f;}
 if(ds>1500&&g.idx.size()>100)return;
 V s=g.hi-g.lo;
 float gr=hill(center.x,center.y);
 u32 tint=colourWall(style);
 if(id==103797832)tint=0xd18b51;
 if(id==104126947||id==104126944){h=22.05f;floors=7;tint=0xc4b4a0;style=1;}
 if(tower)tint=0xc2ac93;
 if(center.x>1128&&center.x<1334&&center.y>880&&h>35)tint=0xe0d9ce;
 if(id==283765167||id==1429728932)tint=0xca8871;
 bool tile=style<=3&&floors<6&&rn()<.63f;
 if(id==103806199||id==98869012)tile=false;
 u32 roof=tile?M(ROOF,choose({0x605954,0x665b57,0x745e50,0x625f5b,0x525354})):M(CONCRETE,choose({0x98938b,0xaaa799,0x887f75,0xaca89e,0xab9f91,0x918b82,0x898581}));
 if(style==7)roof=M(PANEL,0xb6b8b2);
 bool office=id==103797832;
 if(office)orangeOffice(out);
 if(OldHomes::make(out,g,floors,id))office=true;
 for(long k:{103814566,103815864,103815863,103815856,110398529,110398520,110398540,110398533,110398539,104463934,283765167,1429728932,1487063534,1040244817,944515195})if(id==k)office=true;
 if(id==104126947||id==104126944||id==104126945||id==104126950||id==104126954||id==104126970||id==104126971||id==105249928||id==105249930||id==105250095)office=true;
 // Keep the deterministic sequence for unrelated buildings.
 Mesh unused;
 Mesh &m=office?unused:out.at(center,5020,0,0,90),&lo=office?unused:out.at(center,720),&hi=office?unused:out.at(center,206);
 float top=h+gr;
 g.floor(m,top,roof);
 if(tower){
  V p=center.height(top);u32 topBand=M(PANEL,0xe4d2b1);
  for(int side:{-1,1}){
   V shaft=p+X*s.x*(side*.264f);
   m.box(shaft+Z*1.26,{s.x*.34f,s.y*.59f,2.74},topBand);
   m.box(shaft+Z*2.934,{s.x*.215f,s.y*.47f,1.4},M(PANEL,0xd5c6aa));
  }
 }
 u32 wall=M(style==3||style==4?BRICK:PLASTER,tint),trim=M(PLASTER,blend(tint,0xfffbeb,.34));
 u32 sill=M(CONCRETE,shade(tint,.81f));
 float step=h/floors;
 g.edges([&](V a,V b,int ring){
  float l=dist(a,b);if(l<.11f)return;
  V u=unit(b-a),r=cross(u,Z);
  a.z=gr;b.z=gr;
  int bays=roundf(l/(style==1?3.5:style==7?2.24:style==2?3.95:3.27));
  u32 fc=M(WIN,tint);
  bool blank=l<2.8f||(l<9&&rn()<.52f);
  if(gr>.001)m.quad(a-Z*(gr+.1),b-Z*(gr+.1),b,a,sill);
  if(!blank){
   m.quad(a-Z*.082f,b-Z*.082f,b+Z*h,a+Z*h,fc,max(1,bays),floors,0,style*100, r,.72f);
  }else m.quad(a-Z*.082,b-Z*.082,b+Z*h,a+Z*h,wall,0,0,0,0,r,.76f);
  if(tower&&l>3.1f){
   u32 stone=M(PANEL,0xe2d4bc),shadeband=M(PANEL,0xc2b295);
   int k=max(1,int(round(l/2.13f)));
   for(int i=0;i<=k;i++){
    V q=mixv(a,b,i/float(k));
    m.obox(q+Z*.5*h,u*(i%3==0?.64:.365),r*(i%3==0?.93:.52),Z*h,stone);
   }
   for(float k:{.13f,.799f,.982f,1.001f})m.beam(a+Z*(h*k),b+Z*(h*k),1.16,.721,stone);
   for(int j=0;j<max(1,int(l/9));j++){
    V q=mixv(a,b,(j+.5f)/max(1,int(l/9)));
    m.obox(q+Z*(h*.5),u*.85,r*1.16,Z*(h+2.43),shadeband);
   }
  }
  if(ds<680&&l>1){
   float lip=tile?.26:.14f;
   lo.beam(a+Z*(h+.16f),b+Z*(h+.16f),lip+.25,tile?.32f:.48f,tile?roof:trim);
   lo.beam(a+Z*(h-.29),b+Z*(h-.29),.23,.185,sill);
   if(ds<320){
    lo.beam(a+Z*.23,b+Z*.23,.17,.56,M(CONCRETE,0x979181));
    for(int fl=1;fl<floors;fl++){
     if(style==2||style==7||style==1||fl==1||fl==floors-1){
      V p=Z*(fl*step+.02);
      lo.beam(a+p,b+p,style==1?.88f:.31f,style==1?.19f:.20f,style==3?shade(trim,.83):trim);
     }
    }
   }
  }
  if(!inside||blank)return;
  if(l>12){
   int spacing=style==2?3:4;
   if(style!=3)for(int col=0;col<=bays;col+=spacing){
    V pos=mixv(a,b,float(col)/bays);
    lo.obox(pos+Z*h*.5,u*(style==2?.39f:.28f),r*.52f,Z*h,trim);
   }
   if(style<6&&rn()<.46f)lo.obox((a+b)*.5+r*.94f+Z*3.37f,u*5.8f,-r*2.4f,Z*.241f,trim);
  }
  if(near){
   for(int j=0;j<bays;j++){
    V p=a+u*((j+.5f)*l/bays)+r*.047;
    if(j%4==0)hi.tube(p+u*.98,p+u*.98+Z*(h-.18f),.058,M(PAINT,0xd9d3c6),6,0);
    for(int f=0;f<floors;f++){
     V q=p+Z*(.267f*step+f*step);
     hi.beam(q-u*(l/bays*.336f),q+u*(l/bays*.336f),.222,.076,trim);
     if(rn()<(style==1?.85f:.26f)){
      V gg=q-r*.04f+u*(l/bays*.309f)-Z*.375f;
      hi.obox(gg+r*.253,u*.842f,-r*.45f,Z*.51f,M(PAINT,0xd5d3c0));
      hi.tube(gg+r*.48f,gg+r*.508f,.189,M(PAINT,0x57595a),8,2);
     }
    }
   }
  }
 });
 if(!inside&&ds>880)return;
 if(g.pts.size()>=4){
  int count=min(18,max(1,int(s.x*s.y/360)));
  for(int j=0;j<count;j++){
   int k=ri(0,int(g.idx.size()/3)-1)*3;
   V p=g.pts[g.idx[k]]*.32f+g.pts[g.idx[k+1]]*.36f+g.pts[g.idx[k+2]]*.32f+Z*top;
   if(j==0&&s.x>11&&s.y>10&&!tile){
    lo.box(p+Z*1.31,{4.2,5.6,2.71},wall);lo.box(p+Z*2.756,{4.5,5.75,.189},trim);
   }else if(!tile){
    lo.box(p+Z*.513,{1.14,1.23,1.12},M(PAINT,0xcac4b7));lo.pole(p+Z*1.066,.061,.477f,M(PAINT,0x55595a),10,2);
    if(near)for(int t=-2;t<=2;t++)hi.box(p+V(t*.13,0,1.138),{.027,.69,.018},trim);
   }else lo.box(p+Z*.261,{.46,.86,.625},M(CONCRETE,0x88847b));
  }
 }
}
void hills(Parts&o){
 for(int i=-5056;i<5120;i+=128)for(int j=941;j<5120;j+=128){
  Mesh&m=o.at({float(i),float(j)},5800,TERRAIN,0,220);
  int st=m.v.size();bool ok=false;
  for(int v=0;v<=20;v++)for(int u=0;u<=20;u++){
   float x=i+6.4f*u,y=j+6.4f*v;
   float z=hill(x,y)-.12f;
   V n=unit(V(hill(x-3,y)-hill(x+3,y),hill(x,y-3)-hill(x,y+3),6));
   float k=noise2(x*.017f,y*.019f,14)*.19f+.49f;
   u32 c=M(GRASS,blend(0x294331,0x85913d,k));
   int k0=m.vert({x,y,z},n,c,.47*x,-.47*y);
   if(u&&v&&(z>-.03f||m.v[k0-1].p.z>-.03f||m.v[k0-22].p.z>-.03f||m.v[k0-21].p.z>-.03f))m.qidx(k0-22,k0-21,k0,k0-1);
  }
 }
}
int main(){
 Pack b("town");Parts out(b);
 ifstream f("land.txt");int type;long id;
 while(f>>type>>id){
  if(type==3){road(out,f,id);continue;}
  int lv,style;float h;
  if(type==2)f>>lv>>h>>style;
  Shape g;g.read(f);
  if(type==0)land(out,g);
  if(type==1)lake(out,g,id);
  if(type==2)building(out,g,lv,h,style,id);
  if(type==4)g.floor(out.at(g.mid,1300,NOCAST),.011,M(SPORT,choose({0x587979,0x6c9484,0x4b8c81,0xa0584a})));
 }
 out.flush();hills(out);
}
