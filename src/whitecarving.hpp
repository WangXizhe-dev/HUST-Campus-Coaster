// Static white stone landmark. Profile coordinates in metres, after the
// south facade on aerial footage and the east diagonal view of the same artwork.
static void carving(Trio&t,u32 stone){
 auto& b=t.b;auto& m=t.m;auto& d=t.d;
 u32 cut=shade(stone,.84f),edge=shade(stone,.91f),deep=shade(stone,.78f);
 // Closed, fluted section, including the slope of each profile in the normals.
 using Level=array<float,5>; // z, centre x,y, projected halfwidth, depth
 auto loft=[&](vector<Level> a,float expn=1.f,float pleat=0.f,int freq=8,u32 mat=0){
   const int N=64;int L=a.size();
   vector<V> p(L*N);
   auto v=[&](int j,int i)->V&{return p[max(0,min(j,L-1))*N+(i+N)%N];};
   auto f=[&](float x){return copysignf(powf(abs(x),expn),x);};
   for(int j=0;j<L;j++){
     auto [z,x,y,w,h]=a[j];
     for(int i=0;i<N;i++){
       float q=tau*i/N,k=1+pleat*(.84*cosf(freq*q+z*.7)+.32*sinf(2*freq*q-z));
       v(j,i)={x+w*k*f(cosf(q)),y+h*k*f(sinf(q)),z};
     }
   }
   for(int j=0;j<L;j++)for(int i=0;i<N;i++){
     V n=unit(cross(v(j,i+1)-v(j,i-1),unit(v(j+1,i)-v(j,i))+unit(v(j,i)-v(j-1,i))));
     auto ix=b.vert(v(j,i),n,mat?mat:stone,float(i)/N,a[j][0],j==0?.88:1);
     if(j){int l=i==0?N-1:-1;b.qidx(ix+l-N,ix-N,ix,ix+l);}
   }
   for(int i=1;i<N-1;i++){
    b.tri(v(0,0),v(0,i+1),v(0,i),edge);
    b.tri(v(L-1,0),v(L-1,i),v(L-1,i+1),mat?mat:stone);
   }
 };
 // One block between the hems, not daylight between separate columns.
 // aerial footage 00:15, 00:29 and 01:27. The ridge dies away toward the ankles.
 loft({{7.556,0,.097,.222,.254},{7.772,0,.069,.385,.338},
   {7.978,0,.033,.439,.366},{8.752,0,.017,.447,.383},
   {9.523,0,.004,.462,.418},{10.55,0,.009,.474,.481},
   {11.247,0,.012,.526,.509}},.75,.002,6);
 for(int s:{-1,1}){
   float x=s*.425;V axis=unit({s*.16,-1,0}),l=unit(cross(Z,axis));
   m.orb({x,-.268,7.56},{.383,.688,.064},cut,32,12,l,axis,Z);
   loft({{7.533,x+s*.016,-.254,.382,.648},{7.568,x+s*.025,-.246,.405,.67},
    {7.654,x+s*.027,-.247,.399,.673},{7.733,x+s*.022,-.196,.385,.588},
    {7.821,x+s*.008,-.061,.368,.526},{7.885,x,.034,.361,.411}},.588,.005,7);
   loft({{7.698,x,.015,.4,.438},{7.752,x,.02,.426,.464},{7.84,x,.038,.427,.447},
    {7.996,x,.04,.428,.445},{8.268,x,.034,.411,.442},{8.843,x,.028,.407,.444},
    {9.283,x,.033,.414,.458},{9.61,x,.039,.416,.466},{10.231,x,.026,.45,.492},
    {11.32,x,.004,.496,.537}},.753,.01,6);
   for(int j:{-1,1})d.curve({{x,j*.435,7.88},{x,j*.408,8.512},{x,j*.443,9.61},{x,j*.518,11.206}},.012,edge,8);
   d.curve({{x+s*.373,-.151,7.897},{x+s*.23,-.366,7.874},{x-s*.23,-.343,7.803}},.019,edge);
 }
 loft({{11.07,0,.02,1.15,.662},{11.12,0,.014,1.2,.704},{11.2,0,.01,1.19,.696},
 {11.99,-.015,.025,1.073,.631},{12.52,-.029,.02,1.015,.594},{12.89,-.03,.01,1.017,.61},
 {13.54,-.045,0,1.081,.66},{13.85,-.057,.024,1.061,.574},{13.998,-.096,.036,.856,.487},
 {14.12,-.122,.02,.489,.347},{14.174,-.134,.02,.289,.25}},.735,.012,10);
 auto front=[](float z){return z<12.48?-.701f+(z-11.1)*.082f:z<13.6?-.588f-(z-12.48)*.076f:-.673f+(z-13.6)*.4f;};
 for(int s:{-1,1}){
  for(float z:{13.34f,11.96f}){
   float x=s*(z>13?.571:.741)-.035,y=front(z)+.055,w=z>13?.256:.273;
   V right=unit({1,.36*s,0}),o(x,y,z),n=unit(cross(right,Z));
   m.obox(o-Z*.151+n*.007,right*w*1.88,n*.042,Z*.208,edge);
   for(int j=-3;j<=2;j++){
    V l=o+right*(w*j/3.f)+n*.075-Z*(.045f*(1-abs(j)/3.f)),r=o+right*(w*(j+1)/3.f)+n*.075-Z*(.045f*(1-abs(j+1)/3.f));
    m.quad(l-Z*.058,r-Z*.058,r+Z*.062,l+Z*.062,stone);
    d.beam(l-Z*.066,r-Z*.066,.036,.021,cut);
   }
   d.orb(o+n*.096-Z*.046,V(.036),stone,12,7);
  }
  m.beam({-.043,-.513,13.98},{-.086+s*.343,-.241,14.166},.114,.124,stone);
  m.tri({-.06,-.581,13.949},{-.073+s*.354,-.32,14.136},{-.065+s*.324,-.53,13.971},edge);
 }
 m.curve({{-.048,-.699,11.104},{-.065,-.58,12.46},{-.076,-.681,13.54},{-.081,-.529,14.01}},.015,edge,10);
 for(int j=0;j<5;j++){
   float z=13.81-j*.466,y=front(z);
   d.orb({.025,y-.017,z-.012},{.066,.040,.067},cut,20,9);
   m.orb({.025,y-.046,z+.007},{.059,.044,.055},stone,20,9);
 }
 #include "hand.inc"
 loft({{11.255,1.156,-.243,.316,.342},{11.31,1.147,-.235,.334,.35},
 {11.84,1.115,-.128,.341,.366},{12.056,1.074,-.079,.362,.38},{12.29,1.097,-.055,.331,.365},
 {12.56,1.072,.023,.36,.402},{13.45,.905,.02,.334,.401},{13.858,.823,.031,.277,.34},{13.964,.745,.03,.174,.254}},.86,.047,5);
 for(int j=0;j<3;j++){
  float z=12.041+j*.185;
  d.curve({{1.368,-.298,z-.068},{1.21,-.454,z+.046},{.987,-.402,z+.163}},.029,edge);
 }
 // Cap held vertically. An oval rim, recessed bowl, peak and fingers.
 V o(1.109,-.36,10.702),u(.946,0,.324),a(-.324,0,.946);
 m.orb(o,{.239,.374,.542},stone,36,20,u,Y,a);
 m.orb(o+u*.143,{.109,.341,.478},edge,34,16,u,Y,a);
 m.orb(o-a*.355-Y*.037,{.154,.341,.193},stone,28,18,u,Y,a);
 vector<V> rim;
 for(int i=0;i<=52;i++)rim.push_back(o+u*(.213+.041*sinf(tau*3*i/52))+Y*(.354*cosf(tau*i/52))+a*(.462*sinf(tau*i/52)));
 m.curve(rim,.029,edge,12);
 m.orb(o-a*.292+u*.198-Y*.126,{.079,.297,.258},stone,32,18,u,Y,a);
 m.oval(o+u*.243-Y*.204-a*.23,o+u*.277+Y*.319+a*.221,.059,.058,edge,24,12,a);
 m.orb({1.182,-.307,11.143},{.211,.243,.304},stone,24,15);
 for(int j=0;j<4;j++){
  float y=-.493+j*.106;
  m.oval({1.276,y,11.226},{1.389,y,10.853+.021*abs(2-j)},.066,.063,stone,17,10);
 }
 m.oval({1.139,-.398,11.241},{1.07,-.568,10.947},.091,.09,stone,17,10);

 loft({{13.946,-.063,.005,.46,.527},{14.057,-.06,.005,.424,.462},{14.212,-.051,.012,.405,.428},{14.234,-.048,.009,.405,.424}},.86,.009,6);
 // Chiselled planes all use the same unpainted white stone.
 loft({{13.95,-.045,.01,.331,.32},{14.153,-.046,.025,.349,.33},
 {14.26,-.037,.013,.337,.353},{14.439,-.033,.021,.298,.315}},.93);
 #include "relief.inc"
}
