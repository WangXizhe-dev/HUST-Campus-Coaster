// Huxi upper reach. Three distinct profiles, matched to the November/December field views.
// The wide vehicle crossing has a nearly level roadbed. The stone footbridge has the high crown.
void smallScroll(Mesh&m,V q,V x,V z,float scale,u32 color){
 vector<V> spiral;
 for(int j=0;j<=27;j++){
  float a=j*.334f,r=scale*(.08f+.032f*j);
  spiral.push_back(q+x*(r*cosf(a))+z*(r*sinf(a)));
 }
 m.curve(spiral,.009f,color,5);
}
void fangPlate(Mesh&m,Mesh&d,float edge,float side){
 V p(edge*21.784,side*2.7,.161);
 u32 alabaster=M(PLASTER,0xe8e7de),ed=M(91,0xb4b5a9),red=M(PAINT,0x992932);
 m.box(p+Z*.29,{1.107,.205,.614},alabaster);
 for(int k=0;k<3;k++){
  V q=p+X*(edge*(.345f-.345*k))+Z*(.578f+.144*k);
  m.box(q-Z*.137,V(.396,.202,.346),alabaster);
  m.tube(q-Y*.106,q+Y*.106,.197,alabaster,17);
  for(float s:{-1.f,1.f})smallScroll(d,q+Y*.112*s,X*edge,Z,.158,ed);
 }
 for(int j:{1,-1})lettering(m,"fangzhou",p+Y*(.109*j)+Z*.39,.918,.236,.009,red,-X*j,Z);
}
void fangzhou(Parts&out){
 Transform loc({1673.33,1070.45,0},-15.91*deg);Trio t(out,loc.p,745,197);t.set(loc);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 vous=M(91,0x868687),tread=M(92,0xbab6ad),soffit=M(91,0x9a9b96),lip=M(PAINT,0xf4f3f0);
 auto crest=[](float x){return .128f+3.098f*(1-smooth((abs(x)-1.87f)/16.87f));};
 auto soff=[](float x){return -3.96f+5.88f*(1.f-x*x/(17.11f*17.11f));};
 float hw=2.688f;
 // Continuous curved stone fascia and the single arch. No false piers in the opening.
 for(int j=-108;j<108;j++){
  float x=j*.20666667f,x1=x+.20666667f;
  float z0=crest(x),z1=crest(x1),l=max(-5.02f,soff(x)),r=max(-5.02f,soff(x1));
  for(float k:{-1.f,1.f}){
   V a(x,k*hw,l),c(x1,k*hw,r),p(x,k*hw,z0),q(x1,k*hw,z1);
   b.quad(a,c,q,p,vous,.20667f,1.774f,x,0);
   b.beam(p,q,.327,.166,rail);
   b.beam(a+Z*.144,c+Z*.144,.194,.303,lip);
   m.beam(p-Z*.123,q-Z*.123,.155,.041,shade(vous,.675));
   if(j%4==0)d.beam(a+Y*(.003*k)+Z*.267,p+Y*(.003*k)-Z*.14,.008,.009,shade(vous,.76),Y);
  }
  b.quad({x,-hw,z0},{x1,-hw,z1},{x1,hw,z1},{x,hw,z0},tread,.20667f,2*hw,x,0);
  b.quad({x,-hw,l},{x,hw,l},{x1,hw,r},{x1,-hw,r},soffit,2*hw,.20667f,0,x);
  if(j%4==0){
   d.beam({x,hw,l-.002},{x,-hw,l-.002},.011,.015,shade(soffit,.709));
   m.beam({x,-hw,z0+.002},{x,hw,z0+.002},.012,.005,shade(tread,.74));
  }
 }
 for(int j=-17;j<17;j++){
  float x=j*1.24f,x1=(j+1)*1.24f;
  for(int k:{1,-1}){
   V p={x,k*hw,crest(x)},q={x1,k*hw,crest(x1)};
   stoneRail(m,d,p+Z*.067,q+Z*.067,j%2==0);
   d.beam(p-Y*.201*k+Z*.064,q-Y*.201*k+Z*.064,.182,.059,rail);
   d.box(p-Y*.165*k+Z*.182,{.099,.135,.072},frg);
   if(j==16)m.box(q+Z*.61,V(.162,.181,1.192),rail);
  }
 }
 for(int j:{1,-1}){
  for(int k:{-1,1}){
   fangPlate(m,d,j,k);
   // Two planters at the landing, outside the ramps.
   V v(j*21.19,k*3.406,.028);
   m.box(v+Z*.52,{1.88,.874,1.02},M(WOOD,0x644435));
   for(int i=0;i<13;i++){
    V a=v+X*((i-6)*.139);
    d.box(a+Y*(k*.436)+Z*.515,{.017,.021,.979},M(WOOD,0x39291e));
    m.orb(a+Z*1.218+Y*rr(-.123,.123),V(.262,.329,rr(.284,.535)),M(TURF,choose({0x374a24,0x5b722c,0x354a1c,0x754c28})),8,6);
   }
  }
  for(int i=0;i<30;i++){
   float x=3.44f+i*.42f,hh=crest(x),base=crest(x+.423);
   m.block((x+.211)*j,0,base-.067,.424,3.23,hh-base+.103,tread);
   d.block((x+.391)*j,0,hh+.031,.047,3.225,.012,rail);
  }
 }
 t.reset();
}
// The northern mouth, OSM way 944515197. White dressed ribs on a gray spandrel with a
// smaller, open shoulder to either side. This crossing is only seen at a distance.
void chuiDi(Parts&out){
 Transform loc({1765.595,1286.625,0},21.56*deg);Trio t(out,loc.p,660,193);t.set(loc);
 auto&b=t.b;auto&m=t.m;
 u32 skin=M(91,0x868785),limestone=M(PLASTER,0xe4e4dd),grey=M(92,0xaeafa6);
 float hw=6.3;
 auto base=[](float x){return -4.28f+3.87f*(1.f-x*x/(21.43f*21.43f));};
 auto top=[](float x){return .208f+.936f*sat(1-x*x/(24.92f*24.92f));};
 auto shadeArc=[](float x){float dx=(abs(x)-20.125)/2.514f;return -1.834f+1.68f*sqrtf(sat(1-dx*dx));};
 for(int i=0;i<98;i++){
  float x=-24.5+i*.5f,q=x+.5f;
  bool hole=abs(x+.25)>17.5&&abs(x+.25)<22.5;
  float l=top(x),r=top(q),a=base(x),c=base(q);
  auto cross=[&](float z,float z1,u32 mat){
   b.quad({x,-hw,z},{q,-hw,z1},{q,hw,z1},{x,hw,z},mat);};
  cross(l,r,asphalt);cross(a,c,skin);
  if(hole)cross(shadeArc(x),shadeArc(q),skin);
  for(float k:{-1.f,1.f}){
   V p(x,k*hw,l),w(q,k*hw,r),d=p.height(a),v=w.height(c);
   b.beam(d,v,.421,.611,limestone);b.beam(p,w,.429,.24,grey);
   if(hole){
    V a1=p.height(shadeArc(x)),c1=w.height(shadeArc(q));
    b.quad(a1,c1,w,p,skin);
    b.beam(a1,c1,.279,.311,limestone);
   }else b.quad(d,v,w,p,skin);
   for(float h:{.354f,.869f})m.beam(p+Z*h,w+Z*h,.23,.157,limestone);
   if(i%4==0)m.box(p+Z*.606,{.211,.216,1.143},limestone);
   m.beam(p+Z*.52,w+Z*.52,.136,.483,grey);
  }
 }
 t.reset();
}
// Yudai bridge. Stainless concave posts, glazed panels with dotted bird-safe film,
// low double line of white separators and raised kerbs.
void kingfisher(Mesh&d,V p,V x,V up,u32 ink,int style){
 auto dot=[&](float l,float h){return p+x*l+up*h;};
 auto line=[&](float l,float h,float t,float w){d.beam(dot(l,h),dot(t,w),.009,.009,ink,Y);};
 V head=dot(.132,.128);
 for(int i=0;i<21;i++){
  float a=tau*i/21,b=tau*(i+1)/21;
  d.beam(head+x*(.087*cosf(a))+up*(.074*sinf(a)),head+x*(.087*cosf(b))+up*(.074*sinf(b)),.011,.011,ink,Y);
 }
 line(.197,.152,.391,.104);line(.391,.104,.196,.107);
 for(int k:{1,-1})for(int j=0;j<13;j++){
  auto outside=[&](float v){return dot(.135f-.358f*v,.078f-.253f*v+k*.108f*sinf(v*PI));};
  d.beam(outside(j/13.f),outside((j+1.f)/13.f),.011,.011,ink,Y);
 }
 line(-.224,-.171,-.331,-.211);line(-.331,-.211,-.163,-.086);
 for(int i=0;i<4;i++)line(-.159+.019*i,-.079-.014*i,.017+i*.018,.044-.033*i);
 for(int i=0;i<2;i++)line(-.03+i*.049,-.136,-.064+i*.048,-.238);
}
void yudai(Trio&t,float length,float hw){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 silver=M(STEEL,0xc5c5c0),chalk=M(PAINT,0xecebe4),opaque=M(PLASTER,0xe2e2dc),crimson=M(PAINT,0x9c342d);
 float extent=length-2.161f;
 for(float s:{-1.f,1.f}){
  float dy=(hw-.236)*s;
  m.block(0,dy,.382,2*length,.243,.154,silver);
  m.tube({-length,dy-.177f*s,1.513},{length,dy-.177f*s,1.513},.064,silver,12);
  m.block(0,dy-.096f*s,1.306,2*extent,.06,.037,silver);
  int n=24;
  for(int j=0;j<n;j++){
   float x=mixf(-extent,extent,j/(float)n),x1=mixf(-extent,extent,(j+1.f)/n);
   V p(x,dy,.493),q(x1,dy,.493),r(0,-.095*s,.817);
   // Sparse coverage is integrated with the subframe samples of the film.
   b.quad(p,q,q+r,p+r,M(97,0x91aaab));
   m.beam(p-Z*.035,p+r*.677,.064,.067,silver,Y);
   m.beam(p+r*.677,p+V(0,-.177f*s,1.024),.067,.07,silver,Y);
   bool name=j==4||j==11||j==17;
   V letterAxis=X*s;
   if(j%3!=0||name){
    V a=(p+q)*.5+r*.497;
    kingfisher(d,a+letterAxis*(name?.358f:0.f),letterAxis,unit(r),chalk,j%3);
   }
   if(name){
    V a=(p+q)*.5+r*.493;
    lettering(d,j==11?"huxiBird2":j==17?"huxiBird3":"huxiBird1",a-Y*s*.019-letterAxis*.359,.565,.127,.002,chalk,letterAxis,unit(r));
   }
  }
  for(float q:{-1.f,1.f}){
   V center((length-1.08f)*q,dy,.97);
   b.box(center,{2.17,.255,1.177},opaque);
   m.box(center+Z*.584,{2.19,.319,.062},chalk);
   for(int i:{-1,1}){
    m.box(center+X*(i*.367),V(.009,.264,1.17),M(PAINT,0x9b9896));
    lettering(m,"yudai",center+Y*(i*.131),1.784,.426,.011,crimson,-X*i,Z);
   }
  }
  for(float x=-21.7;x<22.1;x+=.392)d.block(x,s*(hw-1.741f),.403,.011,3.37,.005,M(WALL,0x848587));
  // The fascia has a band of four pale grooves, easing into radiused corners.
  for(int j=0;j<4;j++){
   for(float h:{-1.f,1.f}){
    float side=(hw+.024f)*s;
    m.beam({0,side,-.307f-j*.106f},{h*11.08f,side,-.307f-j*.106f},.115,.089,opaque);
    for(int i=0;i<16;i++){
     auto arc=[&](float g){float r=1.914f-.106f*j;return V(h*(11.08f+sinf(g)*r),side,-2.221f+r*cosf(g));};
     m.beam(arc(i*PI/32),arc((i+1)*PI/32),.109,.091,opaque);
    }
   }
  }
 }
}
