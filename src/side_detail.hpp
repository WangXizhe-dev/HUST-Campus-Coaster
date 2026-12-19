// Eastbound stills 04:30.5, 04:34.1, 04:34.8 and an autumn photograph .
void sideDetail(Parts&o){
 auto&b=o.at({1225,858},1062);auto&m=o.at({1221,855},490);auto&d=o.at({1220,857},173);
 auto s=[](float x){
   static vector<V> a;
   if(a.empty()){ifstream f("slope.txt");int n;f>>n;a.resize(n);for(V&v:a){float w;f>>v.x>>v.y>>v.z>>w;}}
   auto i=upper_bound(a.begin(),a.end(),x,[](float x,V v){return x<v.x;});V l=*(i-1),r=*i;
   return mixv(l,r,(x-l.x)/(r.x-l.x));
 };
 u32 concrete=M(CONCRETE,0xaaa598),light=M(PAINT,0xedeade),metal=M(METAL,0x70726f),whitep=M(PLASTER,0xe1e0db),roof=M(PANEL,0x66655a),grass=M(GRASS,0x879643);
 // Slotted drain catches the runoff on both sides of the first crossing. Do not
 // put the grates or advertising boards inside the cycle path.
 for(int k=0;k<56;k++){
   V a=s(1179.48f+k*.81f)-Y*10.222+Z*.017,b1=s(1179.48f+(k+1)*.81f)-Y*10.222+Z*.017;
   m.quad(a,b1,b1+Y*.344,a+Y*.344,M(METAL,0x706f69));
   for(int i=0;i<14;i++){
     V q=mixv(a,b1,(i+.5)/14.f)+Y*.169+Z*.004;
     d.box(q,{.039,.274,.009},M(PAINT,0x303431));
   }
 }
 // Narrow concrete flight and trimmed steps on the grass next to the first zebra.
 // The grass surface is defined by the same interpolation as way().
 for(int k=0;k<1;k++){
   V foot=s(1196.82+k*3.13)-Y*13.85+Z*.143;
   float start=(.196f-foot.z);
   for(int i=0;i<20;i++){
    V p=foot-Y*(.16+i*.357);
    float z=start*(i+1)/20.f;
    m.box(p+Z*(z-.173f),{.856,.377,.365},M(91,0xaba69a));
    d.box(p+Z*(z+.021f)+Y*.17,{.856,.046,.024},light);
   }
   for(float j:{-1.f,1.f}){
     auto u=foot+X*(j*.432);
     m.beam(u+Z*.196,u-Y*7.193+Z*(start+.084),.117,.155,whitep);
   }
 }
 // Clipped box rows along the approach to the A plaza.
 for(int i=0;i<12;i++){
   float x=1197.75f+i*.891f;
   V q=s(x)-Y*15.23+Z*.134;
   float dz=(.18-q.z)/7.21;
   for(int n=0;n<2;n++){
    V a=q-Y*(n*1.47f)+Z*(.39f+dz*(1.39f+n*1.47f));
    m.box(a,{.903,1.19,.892},M(TURF,n?0x754022:0x526328));
    for(int j=-1;j<=1;j++)m.orb(a+X*(.285f*j)+Z*.431,{.305,.618,.167},M(TURF,n?0x6f3626:0x526629),9,6);
   }
 }
 // Short planted pocket separating the north pavement from the bikeway at the A entrance.
 auto edge=[](float x){return smooth((x-1228.426f)/1.23f)*(1.f-smooth((x-1237.21f)/2.416f));};
 for(int i=0;i<56;i++){
   V a=s(1228.43+i*.2)-Y*10.723+Z*.165,b1=s(1228.43+(i+1)*.2)-Y*10.723+Z*.165;
   V p=a-Y*(1.441f*edge(a.x)),q=b1-Y*(1.441f*edge(b1.x));
   b.quad(a,p,q,b1,M(GRASS,0x768335));
   m.beam(p,q,.094,.104,concrete);
   V h=p-Y*1.81,l=q-Y*1.81;
   b.quad(p-Z*.018,h-Z*.018,l-Z*.018,q-Z*.018,M(PAVE,0xbeb5a1));
 }
 // Service arm, small information post, and the curved white streetlight.
 V p=s(1233.69)-Y*11.1+Z*.168;
 Eastbound::cameraArm(m,p,Y,1.269f,4.921f);
 V u=s(1230.13)-Y*11.95+Z*.169;
 m.box(u+Z*1.059,{.089,.107,2.133},M(PAINT,0x7e4a39));
 m.box(u+Z*1.814,{.078,.574,1.119},M(METAL,0x8a887d));
 m.box(u+Z*1.814-X*.047,{.028,.543,1.057},M(PANEL,0x969783));
 d.box(u+Z*1.603-X*.069,{.023,.54,.063},light);
 d.box(u+Z*1.461-X*.069,{.023,.54,.149},M(PAINT,0x525755));
 V e=s(1237.26)-Y*11.273+Z*.176;
 Eastbound::fixture(m,e,Y,7.38f);
 V name=e+Z*3.537+Y*.487;
 m.beam(e+Z*3.51,name+Y*.369,.064,.077,metal);
 m.box(name,{.071,.841,.357},M(PAINT,0x25468a));
 // Main terrace steps. 13 dark treads, pale nosings, and one smooth wheel run
 // between two flights. The top fades into the paved apron by the parking bays.
 V start(1243.663,855.927,-.428),top(1243.311,850.86,1.046);
 auto tread=[&](float x,float t){
  V a=mixv(start,top,t)+X*x;
  a.z+=x*.055f*(1-t);a.y-=x*.008f;return a;
 };
 for(int k=0;k<13;k++){
  float a=k/13.f,c=(k+1)/13.f;
  V l=tread(-3.664,a),r=tread(3.664,a),x=tread(-3.664,c),y=tread(3.664,c);
  V q=l.height(x.z),v=r.height(y.z);
  m.quad(l-Z*.047,r-Z*.047,v,q,M(92,0x736f65));
  b.quad(q,v,y,x,M(92,0xbfb9af));
  d.beam(q+Z*.008,v+Z*.008,.058,.022,whitep);
  m.quad(l-Z*.31,x-Z*.31,x,q,concrete);m.quad(r-Z*.31,y-Z*.31,y,v,concrete);
 }
 for(float j:{-1.f,0.f,1.f}){
  V u=tread(j*3.629f,0),v=tread(j*3.629f,1);
  m.beam(u+Z*.136,v+Z*.103,j?.171:.448,.146,whitep);
 }
 // The pavement rises locally at the top of the wide staircase.
 V anchor(1241.86,840.35,.162);
 for(int j:{-1,1}){
  V p=tread(j*3.66f,1),l=anchor+X*(j*3.394);
  b.quad(top,p,l,anchor,M(PAVE,0xbdb4a6));
  m.beam(p+Z*.031,l+Z*.038,.132,.097,whitep);
  for(int k=0;k<16;k++){
   auto earth=[&](float t,float v){
     V q=mixv(tread(j*3.735f,v),V(j<0?1217.86:1264.655,0,0),t);
     float dz=s(q.x).z;
     q.y=mixf(s(q.x).y-(14.63f+.57f*smooth((q.x-1241.8)/8)),850.815f,v);
     q.z=mixf(dz+.09f,1.039f-.771f*smooth(t),v)+(1-smooth(t/.21))*v*.02;
     return q;
   };
   float a=k/16.f,c=(k+1)/16.f;
   V z=earth(a,1),h=earth(c,1);
   b.quad(earth(a,0),earth(c,0),h,z,grass);
   auto tail=[&](V s){float k=smooth((s.x-1222.f)/16.f);return s-Y*(.274f+1.069f*k)+Z*(.072f-s.z);};
   b.quad(z,h,tail(h),tail(z),grass);
  }
  b.quad(p,l,l.height(.059),p.height(.059),concrete);
 }
 V bin=s(1239.41)-Y*13.68+Z*.152;
 m.pole(bin,.712,.246,M(PAINT,0x817e71),14);m.pole(bin+Z*.653,.137,.252,M(PAINT,0x262723),14);
 m.box(bin+Z*.853,{.575,.531,.083},roof);m.box(bin+Z*.417-Y*.189,{.441,.107,.624},metal);
 V park=s(1248.39)-Y*14.747+Z*.161;
 m.box(park+Z*.477,{.138,.646,.944},M(PAINT,0x224684));
 d.tube(park+Z*.678-X*.068,park+Z*.678-X*.077,.202,light,18);
 V cap=park-X*.083+Z*.676;
 d.box(cap+Y*.045,{.019,.043,.267},M(PAINT,0x28598c));
 d.ring(cap-Y*.015+Z*.059,Y,Z,.074,.019,M(PAINT,0x28598c),13,5);
 for(int k=-1;k<=1;k++)d.box(park-X*.089+Z*.264+Y*(k*.16),{.024,.052,.216},light);
}
