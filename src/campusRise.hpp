// East of the two bridges, the retaining wall, steps and forecourt beside A.
// Attributions: 1483567152, 98865269, 1474046804, 655063745, 104126947 (OSM).
// Eastbound BV1Li4 1335-46, westbound BV1LL4 186-209, autumn BV1JF1 15s & 26.7s.
void campusRise(Parts&o) {
 using namespace Yu;
 const u32 palegray=M(CONCRETE,0xaaa69a),brushed=M(METAL,0x8f999a);
 auto&m=o.at({1240,861},471);
 auto&b=o.at({1256,857},1510);
 auto&d=o.at({1245,851},178);
 // Low masonry fence, broken by the pedestrian stairs up to the northern side.
 for(int j=0;j<2;j++){
  V a=j?V(1204.72,890.56):V(1166.33,892.564),z=j?V(1287.89,886.17):V(1196.24,890.966);
  int N=int(ceil(dist(z,a)/3.24));
  u32 wall=M(CONCRETE,0xb7b29d);
  b.beam(a+Z*.45,z+Z*.45,.224,.968,wall);
  m.beam(a+Z*.93,z+Z*.93,.249,.098,bevel);
  for(int k=0;k<N;k++){
   V u=mixv(a,z,k/(float)N),v=mixv(a,z,(k+1.f)/N);
   m.box(u+Z*.63,{.254,.294,1.39},wall);
   m.beam(u+Z*1.31,v+Z*1.31,.055,.05,steel);
   for(int n=0;n<9;n++)d.box(mixv(u,v,(n+.5)*.11111)+Z*1.127,{.039,.043,.394},steel);
  }
 }
 // The access aisle on the uphill side. The opening toward the street has a stair and a small crossing.
 for(int k=0;k<27;k++){
  float z=-3.853f+k*.1579f;
  V p={1198.766f+k*.104f,883.621f+.519f*k,z};
  m.box(p-Z*2.61,{6.54,.543,5.213},palegray);
  d.box(p+Z*.005,{6.535,.542,.037},bevel);
 }
 for(int side:{-1,1}){
  V start={1198.76f+side*3.159f,883.36f,-3.846f};
  V end={1201.51f+side*3.159f,897.38f,.455f};
  m.beam(start,end,.231,.269,palegray);
  b.quad(start,end,end.height(-5.41f),start.height(-5.41f),palegray);
 }
 // Field-matched wider stairs in side_detail.hpp.
 b.beam({1241.86,840.35,.063},{1240.84,828.84,.076},6.77,.143,pave);
 // Northern apron of A. The road climbs above the narrow bicycle parking,
 // steps face the recessed entrance. See 69807a09 (1.2s), BV1xr4 (36-42).
 V q(1240.59,810.876,0);
 V e=unit(V(.997,-.0698)),n=e.perp();
 b.obox(q+n*19.28+Z*.064,e*114.3,n*7.78,Z*.107,M(ASPH,0x686c6a));
 for(int i=-11;i<12;i++)m.obox(q+e*(4.675*i)+n*19.29+Z*.128,e*2.934,n*.096,Z*.037,linen);
 for(float t:{15.8f,22.94f})m.obox(q+n*t+Z*.157,e*113.93,n*.165,Z*.071,bevel);
 for(int j:{0,1}){
  float span=j?40.7:36.2;
  V a=q+e*(j?38.18:-1.06)+n*31.54;
  b.obox(a+Z*.056,e*span,n*16.22,Z*.104,M(PAVE,0x979387));
  for(int l=0;l<3;l++){
   V p=a+n*(6.9*(l-1));
   m.obox(p+Z*.12,e*span,n*.12,Z*.024,M(PAINT,0xd6c379));
  }
  for(int l=-14;l<=14;l++)m.obox(a+e*(l*span/29)+Z*.126,e*.088,n*13.8,Z*.025,l%7==0?linen:M(PAINT,0xc8b475));
 }
 for(float pos:{-22.3f,24.19f,50.41f}){
  V r=q+e*pos+n*22.96;
  m.pole(r,6.44,.076,brushed);
  m.tube(r+Z*6.434,r+Z*6.38+n*1.52,.046,brushed,7);
  m.obox(r+Z*6.37+n*1.519,n*.825,e*.292,Z*.134,linen);
 }
 V mast(1218.7,846.04,.16); // ring of floodlights visible from the climb
 m.frustum(mast,mast+Z*18.86,.213,.119,frg,14);
 m.ring(mast+Z*18.55,X,Y,1.407,.076,frg,22,6);
 for(int k=0;k<8;k++){
  V v=polar(k*tau/8.f);
  m.beam(mast+Z*18.663,mast+Z*18.64+v*1.366,.111,.072,frg);
  m.obox(mast+Z*18.65+v*1.338,v*.35,v.perp()*.489,Z*.403,frb);
  d.obox(mast+Z*18.643+v*1.535,v*.06,v.perp()*.415,Z*.297,linen);
 }
 // Two bands of clipped shrubs rise along the western side of the A terrace.
 // Photographed from the bicycle lane looking uphill.
 for(int k=0;k<14;k++){
  float x=1200.52f+1.01*k,z=-2.411f+.052f*k;
  V q(x,853.317f,z);
  m.orb(q,{1.201,.831,.648},M(TURF,(k%3)?0x506421:0x5f7428),14,7);
  m.orb(q-Y*1.115+Z*.719,{1.066,.862,.603},M(TURF,(k%4)?0x623023:0x7f3827),14,7);
 }
 for(int i=0;i<13;i++){
  V a(1179.66+i*2.943,850.834-.024*i,.154);
  if(i==5){
   for(float x:{a.x,a.x+1.81f})m.box({x,a.y,a.z+.515f},{.108,.108,1.062},frb);
   m.beam(a+Z*1.058,a+X*1.81f+Z*1.058,.067,.064,frb);
   for(int j=0;j<8;j++)d.box(a+X*(j*.226)+Z*.552,{.035,.035,.991},frb);
   continue;
  }
  m.box(a+Z*.512,{.109,.109,1.061},frb);
  m.beam(a+Z*1.058,a+Z*1.058+X*2.956,.067,.064,frb);
  for(int j=0;j<13;j++)d.box(a+X*(j*.226)+Z*.552,{.035,.035,.991},frb);
 }
 // Yujia Road bends beside clipped shrubs in the gap to the ginkgo avenue.
 for(int i=0;i<24;i++){
  int lane=i/8;
  V p(1416.761+3.894f*(i%8)+.931f*sinf(i),831.63+lane*3.464f+.76f*cosf(i*.832f),.04);
  m.orb(p,{1.402f+.14f*(i%5),1.661f,.719f+.19f*(i%4)},M(TURF,(i%3)?0x475521:0x586022),15,8);
 }
 // Unbuilt area opposite the lake. The earlier parallel hardstands are no longer present.
 V start(1350.12,886.741,.034),end(1561.7,868.81,.034);
 V ax=unit(end-start),up=ax.perp();
 b.quad(start,end,end+up*4.053,start+up*4.053,M(GRASS,0x738544));
 // Kerb, occasional steps and the narrow path round the hillside, west of the junction.
 for(int i=0;i<38;i++){
  V p=start+ax*(i*2.099f),q=p+ax*2.099;
  m.beam(p,q,.249,.176,bevel);
 }
}
