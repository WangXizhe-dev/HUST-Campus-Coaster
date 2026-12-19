#include "architecture.hpp"
#include "fork.hpp"
u32 cement=M(CONCRETE,0xa8a49c),pale=M(CONCRETE,0xc1c0b9),white=M(PAINT,0xf4f2e7),red=M(PAINT,0xd33223),ink=M(PAINT,0x20282b),paint=M(PAINT,0xeae2cc),lemon=M(PAINT,0xf2b321);
void sign(Parts&o){
 V cen(1131.72f,871.2f,.016f);Trio t(o,cen,850,560);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 V right=unit(V(-.25,-1)),up=Z,n=cross(right,Z);
 t.set(Transform(cen,right,-n,up));
 b.block(0,0,-1.27,32.8,3.9,1.303,cement);
 b.block(0,.24,-.1,32,4.4,.25,pale);
 b.block(0,-1.46,.13,32.8,.56,.89,pale);
 for(int i=-32;i<=32;i++){
  m.block(i*.5,-1.6,.98,.043,.052,.66,frg);
 }
 m.block(0,-1.6,1.59,32,.075,.073,frg);
 for(float s:{-1.f,1.f}){
  b.block(s*14.93,12.9,-6.3,2.37,28.6,6.45,cement);
  b.block(s*14.4,.44,-6.3,2.4,4.34,6.45,pale);
 }
 b.block(0,-2.06,-.781,27.82,.195,1.99,ink);
 for(int j=0;j<156;j++){
  float s=j/155.f;
  u32 col=M(PAINT,((int)(23-15*s)<<16)|((int)(184-77*s)<<8)|(int)(169+74*s));
  b.rect({(j-77.5f)*.178f,-2.167,.205},X*.179,Z*1.931,col);
 }
 for(int j=0;j<2;j++)lettering(b,j?"brand2":"brand1",{(j?1:-1)*4.58f-.30f,-2.19,.20},8.36,1.394,.017,M(PAINT,0xfffdf3));
 lettering(m,"frontName",{-11.99,-2.185,-.183},2.02,.309,.012,white);
 for(float r:{.343f,.397f})m.ring({-11.99,-2.185,.557},X,Z,r,.014,white,48,5);
 lettering(m,"emblem",{-11.99,-2.186,.603},.548,.283,.012,white);
 lettering(m,"HUST",{-11.99,-2.186,.421},.48,.087,.012,white);
 // Faint outline of the central teaching block and the pale foliate pattern on the sign.
 u32 per=M(PAINT,0x46b9e1);
 for(int k=0;k<5;k++){
  float h=k==2?.653:k==0||k==4?.477:.363;
  float x=11.418+(k-2)*.799;
  m.rect({x,-2.179,-.199f+.5f*h},X*.798,Z*h,per);
  for(float j=0;j<h-.14f;j+=.118f)d.rect({x,-2.19,-.112f+j},X*.732,Z*.023,M(PAINT,0x359bd7));
  for(int j=-3;j<=3;j++)d.rect({x+j*.101f,-2.194,-.199f+.5f*h},X*.021,Z*h,M(PAINT,0x57bddb));
 }
 m.rect({11.42,-2.18,.551},Z*.363,X*.047,per);
 for(float x:{-10.48f,-9.59f,9.955f,12.42f,13.39f}){
  V mid(x,-2.176,x>12.75f?-.44f:.734f);
  for(int j=0;j<20;j++){
   auto vtx=[&](int k){return mid+(X*sin(k*PI*.1f)+Z*cos(k*PI*.1f))*(k%2?.202f:.345f);};
   d.beam(vtx(j),vtx(j+1),.017,.006,x<0?M(PAINT,0x40b9c2):M(PAINT,0x318ddd),Y);
  }
 }
 // Preserve downstream procedural vegetation sequence.
 for(int k=0;k<30;k++)rr(.02,.31);
 b.block(0,-2.18,1.211,27.91,.06,.075,frg);b.block(0,-2.18,-.817,27.9,.06,.069,frg);
 for(int i=0;i<4;i++){
  V c(-1.62+i*1.076,-2.215,-1.417f);
  d.box(c+Z*.52,{.057,.08,.37},frg);m.tube(c+Y*.1,c,.392f,i==2?M(PAINT,0x1d5298):white,36);
  m.ring(c,X,Z,.362,.047,red,36,6);
  if(i<2)lettering(m,i?"limit":"speed30",c-.023*Y,i?.475:.434,.351,.011,ink);
  else {
   if(i==2)m.beam(c+V(.224,-.027,.246),c+V(-.222,-.027,-.25),.062,.048,red,Y);
   if(i==3){
    V u=c-X*.214-Y*.028;
    m.rect(u+X*.115,X*.234,Z*.097,ink);
    m.quad(u+X*.208-Z*.046,u+X*.359-Z*.128,u+X*.359+Z*.13,u+X*.208+Z*.052,ink);
    m.ring(c-X*.041-Y*.032,X,Z,.113,.028,ink,19,5);
    m.beam(u+X*.417-Z*.098,u+X*.417+Z*.098,.042,.012,ink,Y);
   }
   m.beam(c+V(-.223,-.069,.257),c+V(.223,-.069,-.257),.056,.05,red,Y);
  }
 }
 // Lower road viaduct soffit, close the visible rear ends of the ribs.
 b.block(0,14.6,-1.136,28.75,28.05,1.078,shade(cement,.93));
 b.block(0,28.378,-1.55,28.74,.684,1.476,cement);
 for(int j=0;j<6;j++){
  float x=j*4.44-11;
  b.block(x,14,-1.501,.37,29,.51,shade(cement,.83));m.block(x,14,-1.53,.65,29,.21,cement);
 }
 for(int j=0;j<2;j++)for(int i:{-1,1}){
  V c(i*11.2,j*7.62f+10,.07);
  b.box(c+Z*4.402,{1.337,2.19,9.116},cement);
  b.box(c+Z*8.62,{3.79,2.58,1.65},pale);
  m.box(c+Z*6.646-Y*1.19,{.55,.3,.38},ink);
 }
 t.reset();
}
#include "eastbound.hpp"
#include "yuside.hpp"
void way(Parts&o){
 ifstream f("slope.txt");int N;f>>N;vector<V>p(N);vector<float>w(N);for(int i=0;i<N;i++)f>>p[i].x>>p[i].y>>p[i].z>>w[i];
 // West approach. A C1 vertical transition meets the actual top of the vehicle deck.
 // Clamped approach independent of the track geometry. The last 1.5 m are planar.
 for(int i=0;i<N;i++)if(p[i].x>1580.0f){
    float a=smooth((p[i].x-1580.0f)/16.05f);
    w[i]=mixf(w[i],9.175f,a);
    p[i].z=mixf(p[i].z,.246f,a);
 }
 for(int i=1;i<N;i++){
  V a=p[i-1],b=p[i],c=(a+b)*.5f;float x=c.x,e=w[i-1],h=w[i];
  auto&base=o.at(c,1730);auto&m=o.at(c,320);
  auto strip=[&](float l,float r,float L,float R,float z,u32 col){base.quad(a+l*Y+z*Z,b+L*Y+z*Z,b+R*Y+z*Z,a+r*Y+z*Z,col);};
  strip(-e,e,-h,h,0,M(ASPH,0x64625e));
  // The yellow centre line remains visible. Low arched fences flank the cycle lanes.
  bool crossing=(x>681.1f&&x<685.3f)||(x>927.1f&&x<931.32f);
  if(!crossing){if(x<1467||x>1488)strip(-.061,.061,-.061,.061,.018,M(PAINT,0xddb271));}
  else for(float s=-5.52;s<5.66;s+=.849)strip(s,s+.42,s,s+.42,.03,paint);
  for(int j:{-1,1}){
   V t=Y*j,A=a+t*e,B=b+t*h;
   auto apron=[](float x){return 2.06f-1.17f*(.5f+.5f*cosf(PI*clamp((x-1081.8f)/14.f,0.f,1.f)));};
   if(x>=1135.5f)Eastbound::side(o,base,m,a,b,j,e,h);
   else{
    base.quad(A+Z*.136,B+Z*.136,B+t*(apron(b.x)+.08)+Z*.136,A+t*(apron(a.x)+.08)+Z*.136,M(PAVE,0xc3b8a1));
    m.beam(A+Z*.076,B+Z*.076,.189,.188,pale);
   }
   if(x>679&&x<1083){
    // Paved right up to the shop threshold or the housing fence.
    float distance=j>0?((x<779)?15.09f:12.15f):(x<800?-14.515f:-14.42f);
    float farz=x>966?.164f:.157f;
    V C=(A+Y*j*.85).height(x>958?.144f:.175f);
    V D=(B+Y*j*.85).height(x>958?.144f:.175f);
    if(j<0&&x<966 || j>0){
     V left=(a+Y*distance).height(farz),right=(b+Y*distance).height(farz);
     if(j<0&&x<798){left.y=875.03f-(a.x-682)*.014f;right.y=875.03f-(b.x-682)*.014f;}
     if(j>0&&x>965){left.y=max(left.y,901.56f);right.y=max(right.y,901.56f);}
     base.quad(C,D,right,left,M(PAVE,0xc0b299));
    }
    if(j<0&&x<966&&x>682)m.beam(A+t*1.667+Z*.129,B+t*1.667+Z*.129,.315,.095,M(PAVE,0xc5a86d));
   }
   if(x<934&&x>668&&!crossing){
    V u=A-t*2.69,v=B-t*2.69;
    base.quad(u+Z*.012,v+Z*.012,B+Z*.012,A+Z*.012,M(ASPHRED,0xa95553));
    m.beam(u+Z*.023,v+Z*.023,.147,.018,white);
    if(x>686.21f&&x<926.85f){
     const u32 rail=M(PAINT,0xefebdf);
     V q=u+Z*.046,r=v+Z*.046;
     m.beam(q+Z*.072,r+Z*.072,.038,.04,rail);
     for(int n=0;n<4;n++){
      V l=mixv(q,r,(n+.5)*.25)+Z*.471;
      for(float dir:{-1.f,1.f})m.box(l+X*(dir*.102f)-Z*.19,{.027,.027,.41},rail);
      V prev=l+X*.102;
      for(int k=1;k<=5;k++){
       float ang=k*.2f*PI;
       V next=l+(X*cosf(ang)+Z*sinf(ang))*.102f;
       m.beam(prev,next,.027,.027,rail,Y);prev=next;
      }
     }
     if(i%3==0){m.box(q+Z*.032,{.28,.279,.107},lemon);m.box(q+Z*.302,{.059,.057,.626},white);}
    }
    if(i%18==0){
     V p=u+t*1.32+Z*.029,dir=unit((b-a)*-j);
     for(float k:{-.415f,.415f})m.ring(p+dir*k,dir,t,.267,.028,paint,14,4);
     m.beam(p-dir*.46,p+dir*.15,.072,.012,paint);
     for(float k:{-.42f,.42f})m.beam(p+dir*k,p+t*.42,.062,.013,paint);
     m.beam(p+dir*.32,p+dir*.39+t*.46,.072,.014,paint);
    }
   }
   // The bikeway remains separated east of the pedestrian opening, up to the short drop.
   if(x>931.31f && x<965.18f){
     V u=A-t*2.69f,q=B-t*2.69f;
     m.beam(u+Z*.021,q+Z*.021,.115,.022,paint);
     if(x<951.96f||j>0){
      m.beam(u+Z*.121,q+Z*.121,.054,.041,white);
      if(i%3==1){m.box(u+Z*.055,{.267,.401,.112},lemon);m.box(u+Z*.336,{.061,.064,.64},white);}
      for(int k=0;k<4;k++){
       V c=mixv(u,q,(k+.5f)*.25f)+Z*.558;
       for(float s:{-1.f,1.f})m.box(c+X*(s*.105)-Z*.223,{.028,.029,.47},white);
       m.ring(c,X,Z,.105,.014,white,7,4,0,PI);
      }
     }
   }
   if(x>920.f&&x<966.f){
    auto at=[&](float q){return a.x<=q&&q<b.x;};
    V u=A-t*2.69f;
    if(j<0&&at(932.2f))marker(m,u,unit(b-a));
    if(j>0&&at(925.83f))marker(m,u,unit(a-b));
    if(((j<0&&at(925.91f))||(j>0&&at(932.34f)))||(j<0&&at(951.32f)))SlopeEntry::caps(m,u);
    if(j>0&&at(933.1f))Eastbound::limitSign(m,A+t*1.12f+Z*.151f,unit(b-a));
   }
   if(x>953&&x<1106&&j==1){
    V c=(A+B)*.5+t*2.39;
    V edge=(c-t*(2.33f-apron(a.x))).height(.16);
    float l=-(float)c.z;
    if(x<1008.f){
     V safe=edge-Y*.455,step=unit((b-a).xy())*1.068;
     m.pole(safe,1.177,.032,M(METAL,0x595d5b),7);
     for(float z:{.794f,1.137f})m.beam(safe-step*.5f+Z*z,safe+step*.5f+Z*z,.064,.078,M(METAL,0x737875));
     for(int k=0;k<5;k++)m.box(safe+step*((k-2)*.2f)+Z*.58f,{.024,.034,1.029},M(METAL,0x595d5b));
    }
    m.box(edge+Z*.461,{1.15,.118,.94},M(TURF,0x324b20));
    for(int q=0;q<7;q++){
     float len=rr(.36f,.86f)+clamp(l,0.f,4.4f)*rr(.008,.32);
     V pt=edge-t*rr(.37,.53)+X*rr(-.54,.56)+Z*.15;
     m.oval(pt+Z*.42,pt-Z*len,.221,.145,M(TURF,choose({0x405624,0x32442a,0x617037})),7,5);
    }
   }
   if(x<1245&&x>938){
    V u=A+t*(x>=1135.5f?Eastbound::edgeEnd(a.x,j):apron(a.x)),v=B+t*(x>=1135.5f?Eastbound::edgeEnd(b.x,j):apron(b.x));
    if((j>0||x<1082.35)&&x<1129){
     float f=clamp((x-1097.f)/26.f,0.f,1.f);
     V q=u.height(.188-f*1.17f)+t*(.9f+f*.67f),s=v.height(.188-f*1.17f)+t*(.9f+f*.67f);
     base.quad(u,v,s,q,M(PLASTER,0xcac5bb));
     if(j>0&&x>1064.f)base.quad(q,s,s+t*2+Z*1.21,q+t*2+Z*1.21,M(GRASS,0x707a3e));
     if(j==-1&&x>965&&x<1082.35){
      // Shallow set-back with an open ground-floor screen and concrete piers.
      V l=u.height(.14f),r=v.height(.14f);
      base.quad(u,v,r,l,M(PLASTER,0xd3ccb6));
      if(x>984.f){
       V strip=-t*.007;
       m.quad(l+strip-Z*.282,r+strip-Z*.282,r+strip,l+strip,M(91,0x6a6352));
       for(int j=0;j<3;j++){
        V p0=mixv(l,r,j*.328f+.172f),q0=mixv(u,v,j*.328f+.17f);
        float width=.072f+.041f*sinf(i*9.6f+j*21.51f);
        float end=.38f+.32f*cosf(i*13.13f+j*7.753f);
        if(end>=.372f&&p0.z-q0.z>1.3f)
         m.tri(p0+X*width+strip*1.23-Z*.273f,p0-X*width+strip*1.22-Z*.273f,mixv(p0,q0,end)+strip,M(91,(i+j)%3==0?0xa09c87:0xb6b19e));
       }
      }
      base.quad(l,r,r+t*4,l+t*4,M(CONCRETE,0xd1cfc2));
      bool mesh=x>1020.f;
      const u32 rail=M(METAL,0x303737);
      m.beam(l+Z*.097,r+Z*.097,.236,.204,M(SLAB,0x968979));
      float h=mesh?1.992:1.563;
      for(float z:{.242f,h-.09f,h})m.beam(l+Z*z,r+Z*z,.069,.046,rail);
      for(int k=0;k<7;k++)m.box(mixv(l,r,k/7.f)+Z*(.5*h+.096),{.03,.044,h-.16},rail);
      if(mesh){
       for(int k=0;k<7;k++){
        V a=mixv(l,r,(k+.5f)/7.f)+t*.032;
        m.box(a+Z*1.064,{.033,.044,1.716},M(METAL,0x343538));
       }
       for(int z=0;z<3;z++)m.beam(l+Z*(.29f+z*.79f)-t*.056f,r+Z*(.29f+z*.79f)-t*.056f,.021,.031,M(METAL,0x676e6e));
      }
      if(i%5==0)m.box(l+Z*(.5*h),{.151,.162,h+.10f},white);
     }
     if(j>0&&x>1066&&x<1128){
      m.orb(q-Z*.034-t*.344,{1.386,1.243,.696},M(TURF,(i%11<3)?0x714133:0x536037),13,8);
      if(i%4==1)m.orb(q-Z*.368-t*1.143,{1.858,1.189,.915},M(TURF,0x445322),11,6);
     }
    }
    if(x>1128&&x<1136)base.quad(u,v,v.height(.16),u.height(.16),cement);
    if(x>=1135&&x<1168){
     V q=u.height(.18)+t*7.35,s=v.height(.18)+t*7.35;
     base.quad(u+Z*.072,v+Z*.072,s,q,M(GRASS,0x758b4b));
     m.beam(u+Z*.131,v+Z*.131,.25,.34,pale);
     if(i%3!=0&&x<1161)m.orb(u+t*1.21+Z*1.158,{1.636,1.356,1.187},M(TURF,0x364a1b),10,7);
    }
    if((j<0&&x>1082.35&&x<1129||x>=1168)&&!(j<0&&x>1240.025)){
     V q=u.height(.18)+t*7.21,s=v.height(.18)+t*7.21;
     if(x>=1168 && j>0 && x<1245){
      V C=u.height(mixf(u.z,.12f,.372f))+t*.238,D=v.height(mixf(v.z,.12f,.372f))+t*.238;
      if(x<1195.59||x>1201.86)base.quad(u+Z*.064,v+Z*.064,D,C,M(CONCRETE,0xbab19e));
      if(x<1195.59||x>1201.86)m.beam(C,D,.316,.147,pale);
      if(x<1195.59||x>1201.86)base.quad(C,D,s,q,M(GRASS,0x898543));
      if(i%3==0 && !(x>1193&&x<1209))m.orb(q+Z*.026,{2.27,1.304,.901},M(TURF,i%2?0x486028:0x61682a),11,7);
     }else base.quad(u+Z*.073,v+Z*.073,s,q,M(GRASS,0x8b934c));
     m.beam(u+Z*.131,v+Z*.131,.25,.34,pale);
     if(i%3==0&&!(x>1086&&x<1097)&&!(x>1166&&x<1254))m.orb(q,{2.36,1.64,1.24},M(TURF,0x535f23),10,7);
     if(j<0&&x>1082.35&&x<1083.38)base.quad(u,u.height(.18),q,u+t*6.87,M(PLASTER,0xaaa69e));
    }
    if(j<0&&x>1113&&x<1129){
     V q=u+t*1.05+Z*1.23f;
     if(i%2==1)m.orb(q,{1.29,1.12,1.137},M(TURF,0x485722),13,7);
    }
    if(x>1109.7&&x<1110.8&&j==-1){
     // The narrow storm drain goes all the way across the carriageway at the foot of the slope.
     m.rect(a+Z*.021f,X*.34f,Y*(2.f*e),M(METAL,0x5e6668));
     for(int i=-43;i<44;i++)m.rect(a+Y*(.236f*i)+Z*.026f,X*.125f,Y*.083f,ink);
    }
    if(x<1129||x>1168){
     V q=u.height(.09),s=v.height(.09);
     if(j<0||x>1168||x>1096&&x<1129){}
     else{base.beam(q,s,.32,.23,pale);m.beam(q+Z*.57,s+Z*.57,.35,1.,M(TURF,0x4b6623));}
    }
   }
   if(j>0||x<1470.1||x>1485.21){
    if(x<1135.5)m.beam(A-t*.31+Z*.009,B-t*.31+Z*.009,.125,.016,paint);
    else m.beam(A-t*.134+Z*.007,B-t*.134+Z*.007,.159,.013,M(ASPH,0x504e4b));
   }
   // Old and current recordings both show narrow transverse crossings at the stairs.
   if((x>1197.13&&x<1200.72)||(x>1242.42&&x<1246.28)){
    for(int k=0;k<13;k++){
     V u=a+t*(.29+k*.799)+Z*.031,v=b+t*(.29+k*.799)+Z*.031;
     base.quad(u,v,v+t*.398,u+t*.398,paint);
    }
   }
   if(x>965&&x<1135.5f){
    float push=j==1?4.61:4.14;
    V u=a+t*push+Z*.03,v=b+t*push+Z*.03;
    m.beam(u,v,.134,.019,paint);
    if(j==-1&&x>1111.42&&x<=1112.47)marker(m,u,unit(b-a));
    if((j==-1&&x>1112.42&&x<1197.12)||(j==1&&x>964.6&&x<1197.12)){
     if(i%2==1){m.box(u+Z*.059,{.245,.41,.12},lemon);m.box(u+Z*.374,{.055,.054,.74},white);}
     for(float h:{.234f,.64f})m.beam(u+Z*h,v+Z*h,.035,.043,white);
     for(int k=0;k<5;k++)m.box(mixv(u,v,.2*k)+Z*.444,{.024,.025,.4},white);
    }

   }
   if(i%26==0&&(x<934||x<993&&j>0))lamp(m,A+t*1.04+Z*.107,-t,6.73);
  }
 }
 // Rotate the edge of the western approach onto the skewed bridge bearing.
 // Preserve both lane widths and kerbs. Lateral distance varies continuously.
 V center=V(1619.34,849.15)-polar(-1.96f*deg,22.2f);
 V v=polar(-1.96f*deg).perp();
 for(auto& part:o.list)for(auto& vert:part.second.v){
   V& r=vert.p;
   if(r.x<=1580.0f||fabsf(r.y-850)>24.f)continue;
   float k=smooth((r.x-1580.0f)/17.69f),l=r.y-849.9000f;
   r.x+=k*(center.x-1597.69f+v.x*l);
   r.y+=k*(center.y-849.9f+(v.y-1.f)*l);
   if(l>9.16f||l<-9.16f)r.z+=.027f*smooth((r.x-1592.f)/4.f);
 }
}
void crosswalks(Parts&o){
 for(float x:{1478.f}){
  V c(x,x<1400?868.7:857.36,.103);V u=unit(V(1,x<1400?-.002:-.079)),v=u.perp();
  auto&m=o.at(c,540);
  for(float side:{1.f,-1.f}){
   V p=c+u*4.768f*side-v*11.419f;
   V prev=p-v*6.879;
   for(int i=1;i<=12;i++){
    float a=i*PI/24;
    V q=p+u*(side*7.019f*(1-cosf(a)))+v*(7.67f*sinf(a)-6.879f);
    m.tri(p+v*2.335,prev,q,M(ASPH,0x69655f));
    m.beam(prev+Z*.046,q+Z*.046,.15,.121,pale);
    prev=q;
   }
  }
  m.rect(c-v*10.52-Z*.003,u*9.74,v*11.722,M(ASPH,0x686660));
  for(float s:{-1.f,1.f}){
   for(int j=-12;j<=12;j++)m.rect(c+u*s*10.95+v*j*.83-Z*.006,u*3.87,v*.399,paint);
   m.rect(c+u*s*13.69-v*s*5.24,u*.34,v*10.37,paint);
   for(int j=0;j<2;j++){
    V p=c+u*(s*15.9)-v*(s*(2.13+j*3.79));
    m.rect(p,u*3.74,v*.18,paint);
    for(int k:{-1,1})m.beam(p+u*s*1.86,p+u*s*.36+v*k*.622,.131,.025,paint);
   }
   V pole=c+u*s*8.57+v*s*11.709;
   m.pole(pole,7,.139,frw,10);
   m.beam(pole+Z*6.77,pole+Z*6.77-v*s*7.56,.176,.21,frw);
   V light=pole+Z*6.62-v*s*6.51;
   m.box(light,{.265,1.066,.71},ink); V near=light+v*s*1.086;m.box(near,{.252,.431,1.226},ink);
   for(int j=-1;j<=1;j++)m.tube(near+Z*.354*j+u*.149,near+Z*.354*j-u*.149,.146,j==-1?M(LAMP,0x38c98b):M(PAINT,0x362b25),14);
  }
  for(int j=-5;j<=5;j++)m.rect(c+u*j*.85-v*14.306+Z*.043,u*.463,v*3.21,white);
 }
}
void canvas(Parts&o,V c,float a){
 auto&m=o.at(c,730);auto&d=o.at(c,190);
 u32 fabric=M(CLOTH,0xf6efdb);
 m.pole(c,4.21,.077,frg,10);
 auto pt=[&](float k,float t){
  float s=.5+.5*cosf(6*k);return c+polar(k+a,t*(3.12+2.63*s*s),4.32-3.31*powf(t,.67f)+.89*t*t-1.76*t*t*s);
 };
 for(int j=0;j<96;j++){
  float v=j*tau/96,w=(j+1)*tau/96;
  for(int k=1;k<=14;k++){
   V p=pt(v,(k-1)/14.f),q=pt(w,(k-1)/14.f),r=pt(v,k/14.f),s=pt(w,k/14.f);
   m.quad(p,r,s,q,fabric);
   if(j%16==0)d.tube(p+Z*.03,r+Z*.03,.024,white,5);
  }
  d.tube(pt(v,1),pt(w,1),.034,white,6);
 }
}
#include "boulevardmeadow.hpp"
#include "frontage.hpp"
#include "eastturn.hpp"
#include "campusRise.hpp"
#include "side_detail.hpp"
#include "residence.hpp"
int main(){Pack q("boulevard");Parts o(q);way(o);sign(o);meadow(o);crosswalks(o);Yu::run(o);eastThirdTurn(o);campusRise(o);hillResidence(o);sideDetail(o);}
