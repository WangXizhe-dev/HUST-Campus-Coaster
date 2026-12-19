// Front parapets, skylights, cores and entry porches visible on the side facing East 9.
// Compare the successive roof heights in the north aerial, not the river overhang.
void terraces(Parts&out){
 ifstream in("tierplanes.txt");
 u32 bone=M(PANEL,0xf1f0ed),pale=M(PLASTER,0xf4f3ee),edge=M(METAL,0xc0c9cd);
 u32 vent=M(GRATE,0x444e54),jamb=M(METAL,0x344551),reveal=M(PANEL,0x575c60);
 u32 gantry=M(GLASSBLUE,0x1a3e4d);
 for(int k=0;k<4;k++){
  V a,ax,n;float w,deep,s[5]={};
  in>>a.x>>a.y>>ax.x>>ax.y>>n.x>>n.y>>w>>deep>>s[1]>>s[2]>>s[3]>>s[4];
  assert(in);a.z=ax.z=n.z=0;
  Trio part(out,a+ax*32+Z*18,724,265);
  auto&b=part.b;auto&m=part.m;auto&d=part.d;
  V dir=cross(ax,n).z>0?ax:-ax;
  auto pt=[&](float x,float y,float z){return a+ax*x+n*y+Z*z;};
  auto fit=[&](Mesh&h,float l,float r,float y0,float y1,float z0,float z1,u32 color){
   h.obox(pt((l+r)*.5,(y0+y1)*.5,(z0+z1)*.5),dir*(r-l),n*(y1-y0),Z*(z1-z0),color);
  };
  for(int j=0;j<4;j++){
   float z=(j+4)*4.396f,L=s[j],R=s[j+1],W=R-L;
   // Reflection is broken by pale, opaque square roof panels mounted above the slabs.
   fit(b,L+.18,R-.15,-deep+.13,-.26,z+.072,z+.197,M(PANEL,0xd2dce0));
   for(int x=0;x<=4;x++){
    float at=L+.25+(W-.49)*x*.25;
    fit(m,at-.087,at+.087,-deep+.17,-.22,z+.128,z+.34,reveal);
   }
   for(int r=0;r<=5;r++){
    float y=-.28-(deep-.52)*r*.2;
    fit(m,L+.25,R-.21,y-.088,y+.088,z+.153,z+.34,reveal);
   }
   fit(b,L-.02,R+.06,-.33,.21,z-.099,z+.532,pale);
   fit(m,L-.05,R+.085,-.32,.29,z+.501,z+.61,edge);
   fit(b,L-.08,L+.23,-deep+.05,.17,z-.048,z+.49,bone);
   fit(m,L-.105,L+.24,-deep+.1,.231,z+.446,z+.559,edge);
   for(int i=0;i<=6;i++){
    float y=-.45-i*(deep-.84)/6;
    fit(d,L+.023,L+.094,y-.036,y+.036,z+.53,z+.942,jamb);
   }
   fit(m,L+.02,L+.095,-deep+.41,-.446,z+.919,z+1.014,jamb);
  }
  // Ventilated strip; the last corner has a service housing, not another stair.
  float z=35.168;
  float c=k==0?w-8:k==1?w-11:w-7;
  fit(b,c-5,c+4.7,-11.9,-3.9,z,z+2.696,bone);
  fit(m,c-5.38,c+5.03,-12.133,-3.63,z+2.608,z+2.88,pale);
  fit(m,c-3.4,c+3.4,-3.96,-3.84,z+.42,z+2.11,vent);
  for(int j=0;j<4;j++){
   float x=c-4+j*2.38;
   fit(m,x-.82,x+.82,-3.58,-1.9,z,z+1.42,bone);
   fit(m,x-.707,x+.707,-3.44,-2.04,z+1.415,z+1.485,vent);
   fit(m,x-.69,x+.69,-1.9,-1.86,z+.34,z+1.16,reveal);
  }
  if(k<=1){
   // Recesses between the white stair core and the ground floor's long window band.
   float l=k==0?55.9:58.9,r=k==0?68.5:71.3;
   fit(b,l,r,-5.59,-.13,.027,5.03,bone);
   fit(b,l+.06,r-.58,-5.57,-.04,5.016,8.91,gantry);
   fit(b,l-.03,r-.13,-5.5,-4.8,.11,8.52,gantry);
   fit(b,l-.18,r+.12,-5.1,.08,4.996,5.308,pale);
   fit(b,l-.17,r+.14,-5.58,.052,8.312,8.829,bone);
   for(float cx:{l+.39,r-.71})fit(m,cx-.265,cx+.265,-4,.025,4.99,8.513,pale);
   if(k==0){
    fit(m,l+.55,l+4.18,-.194,.012,.18,3.43,gantry);
    fit(m,l+4.48,l+5.66,-.194,-.019,1.24,2.56,vent);
    fit(m,l+.42,l+4.51,-.29,.8,3.364,3.608,pale);
   }else{
    for(float h:{1.73f,3.246f})fit(m,l+1.13,r-1.57,-.171,.012,h,h+.197,vent);
   }
   // Lower flank and two recessed glass doors.
   float gate=k==0?42.94:52.88;
   for(float x:{gate,7.31f}){
    if(k==0&&x<15)continue;
    float y=x>30?-1.87f:-.835f;
    fit(b,x-2.45,x+2.45,y-3.94,y,.079,4.55,gantry);
    for(int j=-2;j<=2;j++)fit(m,x+j*1.11-.059,x+j*1.11+.059,y-.12,y+.082,.085,4.57,edge);
    for(float h:{3.28f,3.547f,4.32f})fit(m,x-2.25,x+2.25,y-.07,y+.08,h,h+.073,edge);
    for(float u:{-2.5f,2.5f})fit(b,x+u-.252,x+u+.252,y-4.13,.36,.08,4.648,bone);
    fit(b,x-2.934,x+2.934,y-3.72,.91,4.48,4.831,bone);
    fit(m,x-2.56,x+2.56,y+.03,7.14,.05,.233,M(PAVE,0xd7d8d4));
   }
   for(int j=0;j<6;j++){
    float x=(k?23.4f:28.3f)+j*1.99f;
    fit(m,x-.98,x+.98,-.23,.18,.3,1.595,vent);
   }
  }
  if(k==0||k==1){
   // Thin dark ventilation recesses and the set-back floor sashes.
   for(int j=1;j<=7;j++){
    float l=j<5?0:s[j-4],z=4.396f*j;
    if(j>1){
     float x0=l+.08,x1=w-.16;
     fit(m,x0,x1,-.09,.315,z-.48,z-.166,M(GRATE,0xa7a9a6));
     fit(m,x0,x1,.287,.36,z-.176,z-.057,M(METAL,0xd4d2cb));
    }
    float x0=(j>1?l+1.2:2.15),x1=j<2?(k?34.55:40.36):w;
    if(x1-x0>2)fit(m,x0,x1,-.06,.16,z+.721,z+.805,M(METAL,0x9b9e9a));
   }
   float top=35.17;
   V p=pt(-.7,-deep+.15,top),q=pt(w*.43,-deep+.15,top);
   m.beam(p+Z*.51,q+Z*1.464,.26,.89,bone);
   for(int j=0;j<16;j++){
    float u=(j+.12)/16.f;
    auto x=mixv(p,q,u);m.beam(x,x+Z*(.56+.99*u),.118,.124,edge);
   }
  }
  // Paving just outside these façades and the grass verge.
  if(k<2){
   fit(b,-.9,w+2.,5.838,9.45,.062,.211,M(ASPH,0x47464a));
   for(float v:{5.83f,9.48f})fit(m,-.94,w+2.,v-.086,v+.086,.115,.272,M(PAVE,0xc5c6bd));
  }
 }
 // The spandrel and narrow glazed roof on the connecting span.
 Trio t(out,{1557,412,12},721,228);auto&b=t.b;auto&m=t.m;
 V P={1541.18f,403.14f,0},Q={1571.06f,418.43f,0};
 V u=unit(Q-P),v=unit(cross(Z,u));
 for(float y:{-.16f,-7.04f}){
   V A=P+v*y,B=Q+v*y;
   for(int i=0;i<4;i++){
    V a=mixv(A,B,i*.25),z=mixv(A,B,(i+1)*.25);
    b.beam(a+Z*(i%2?11.2:15.95),z+Z*(i%2?15.95:11.2),.39,.64,M(METAL,0x39434a));
   }
   b.beam(A+Z*11.465,B+Z*11.465,.788,1.066,edge);
   b.beam(A+Z*16.288,B+Z*16.288,.812,.55,bone);
 }
 for(int i=0;i<=12;i++){
  V p=mixv(P,Q,i/12.f);m.beam(p+Z*16.54,p-v*7.13+Z*16.54,.128,.179,jamb);
 }
 // Low red-brown auditorium lies inside the river-facing forecourt.
 V a={1587,437,0},z={1618,449.2,0},y={1621.9,420,0},h={1593.3,417,0};
 u32 russet=M(PANEL,0x8b4a42);
 for(auto pair:vector<pair<V,V>>{{a,z},{z,y},{y,h},{h,a}}){
   V aa=pair.first,bb=pair.second;
   b.beam(aa+Z*5.15,bb+Z*5.15,.51,10.31,russet);
   m.beam(aa+Z*10.37,bb+Z*10.37,.41,.23,edge);
 }
 b.quad(a+Z*10.23,h+Z*10.23,y+Z*10.23,z+Z*10.23,M(PANEL,0xb8babc));
 for(int i=0;i<11;i++)m.beam(mixv(a,z,.024f+.092f*i)+Z*10.31,mixv(h,y,.024f+.092f*i)+Z*10.31,.17,.11,edge);
}
