// End of East Third Road, filmed toward the T-junction and the traffic marshal in BV1Li4y197MA.
void cycleSeparator(Mesh&m,V p,V q){
 const u32 rail=M(PAINT,0xf3f0e5);V diff=unit(q-p);V normal=diff.perp();
 int n=max(1,int(roundf(dist(p,q)/.302f)));
 m.beam(p+Z*.087,q+Z*.087,.038,.039,rail);
 for(int k=0;k<n;k++){
  V b=mixv(p,q,(k+.5f)/n)+Z*.475;
  for(int t:{-1,1})m.box(b+diff*(t*.123)-Z*.187,{.026,.026,.391},rail);
  V cur=b+diff*.123;
  for(int j=1;j<=5;j++){
   float a=j*PI*.2f;
   V nxt=b+(diff*cosf(a)+Z*sinf(a))*.123f;
   m.beam(cur,nxt,.026,.026,rail,normal);cur=nxt;
  }
  if(k%10==0){
   V c=b-Z*.437;
   m.box(c,{.283,.284,.089},lemon);
   m.box(c+Z*.266,{.067,.069,.616},white);
  }
 }
}
void directionSign(Mesh&m,V loc,V right,bool speed){
 const u32 roadblue=M(PAINT,0x155090),metal=M(METAL,0x83898d);
 V f=cross(right,Z);V c=loc+Z*2.973;
 m.pole(loc,3.031,.063,metal,10);
 m.obox(c,right*1.114,f*.089,Z*1.424,white);
 m.rect(c+f*.047,right*1.045,Z*1.349,roadblue);
 if(!speed){
  V a=c+f*.072+V(0,0,.279),p=a-right*.235;
  m.beam(p-Z*.619,p,.124,.034,white,f);
  m.beam(p,a+right*.371,.129,.037,white,f);
  for(float s:{-1.f,1.f})m.beam(a+right*.396,a+right*.068+Z*(s*.297),.098,.038,white,f);
 }else{
  V l=c+f*.069+Z*.126;
  m.tube(l,l+f*.07,.483,white,36);
  m.ring(l+f*.077,right,Z,.435,.049,red,36,7);
  lettering(m,"speed30",l+f*.105,.54,.394,.014,ink,right);
  m.tube(loc,loc+Z*1.167,.074,roadblue,10);
  m.ring(loc+Z*1.038,X,Y,.079,.013,white,9,6);
 }
}
void fanPalm(Mesh&m,V p,float h){
 m.frustum(p,p+Z*h,.174,.113,M(BARK,0x644c34),9);
 V top=p+Z*h;
 for(int j=0;j<38;j++){
  V dir=polar(2.39996*j),v=dir.perp();float fall=(j%6)*.259f;
  V c=top+dir*(.33+.13*fall)+Z*(.5f-fall*.38);
  V a=c+dir*1.376+Z*(.61f-1.05f*fall);
  u32 tone=M(TURF,j%2?0x364f2a:0x506430);
  m.beam(top,c,.026,.026,tone);
  for(int k=-5;k<=5;k++){
   V q=a+v*(k*.121)-Z*(.009*k*k);
   m.quad(c-v*.046,q-v*.044,q+v*.045,c+v*.031,tone);
  }
 }
}
void eastThirdTurn(Parts&o){
 V center(562,888,.03f);
 auto&b=o.at(center,1300);auto&m=o.at(center,370);auto&d=o.at(center,162);
 // Across the road is the edge of the experimental compound. The T-junction is open in the middle.
 auto wall=[&](V left,V right,float h,u32 c){
  b.beam(left+Z*.5*h,right+Z*.5*h,.39,h,c);
  m.beam(left+Z*h,right+Z*h,.51,.163,M(SLAB,0x948e7e));
  m.beam(left+Z*.18,right+Z*.18,.48,.313,M(SLAB,0x756d60));
  int n=max(1,int(round(dist(right,left)/6.62)));
  for(int j=0;j<=n;j++)m.box(mixv(left,right,float(j)/n)+Z*.5*h,{.562,.556,h+.122f},shade(c,.949));
 };
 u32 wallTint=M(PLASTER,0xd0c2a4);
 wall({430.6,900.2},{491.19,899.85},2.22,wallTint);
 wall({505.81,899.79},{628.21,899.05},2.22,wallTint);
 wall({628.21,899.05},{649.16,915.39},2.22,wallTint);
 wall({490.091,839.83},{490.443,882.482},2.32,M(BRICK,0x965f4d));
 for(int k=0;k<20;k++){
  V p={490.091f+.0176f*k,839.91f+k*2.12f,2.37};
  m.pole(p,.751,.026,frb,7);
  for(int h=0;h<6;h++)d.beam(p+Z*(h*.119f),p+Y*2.127f+X*.0176+Z*(h*.119f),.012,.017,frb);
 }
 // Alternating low cycle-rail runs at the foot of the brick wall.
 for(int k=0;k<5;k++){
  V p={493.871f,841.1f+k*8.133f,.047};
  cycleSeparator(m,p,p+Y*6.973);
 }
 for(float x:{491.189f,505.819f})m.box({x,899.837,1.343},{.732,.731,2.7},wallTint);
 for(int k=0;k<47;k++){
  V p(491.5f+k*.296f,899.84,.077),u=X*.317;
  m.beam(p,p+u+Z*1.261,.056,.048,frg);
  m.beam(p+u,p+Z*1.261,.056,.048,frg);
 }
 // main street, two cycle lanes and a narrow verge with plane trees
 auto east=[&](float x,float y,float z){return V(x,890.10f-(x-499)*.0031f+y,z);};
 for(float j:{-1.f,1.f}){
  V a=east(508,j*3.741f,.025),z=east(668.7f,j*3.741f,.025);
  V off=Y*j;
  b.quad(a,z,z+off*3.446,a+off*3.446,M(ASPHRED,j<0?0x985c52:0x9d5850));
  if(j<0)b.quad(a+off*3.399,z+off*3.399,z+off*7.8,a+off*7.8,M(PAVE,0xb5a791));
  else b.quad(a+off*3.399,z+off*3.399,z+off*5.764,a+off*5.764,M(PAVE,0xbeb39f));
  d.beam(a+off*3.342+Z*.014,z+off*3.342+Z*.014,.128,.031,paint);
  for(int k=0;k<7;k++){
   float x=510+k*21.69;
   V l=east(x,j*3.676f,.026),r=east(x+21.57f,j*3.676f,.026);
   if(j<0&&k==0)l=east(529.f,j*3.676f,.026);
   cycleSeparator(m,l,r);
  }
  for(float x=525;x<648;x+=8.86){
   V tree=east(x,j*4.41f,.041);
   m.box(tree,{1.407,.958,.109},M(DIRT,0x806a4d));
   for(int q:{1,-1})m.box(tree+X*q*.774+Z*.023,{.125,1.039,.142},pale);
  }
 }
 for(int k=0;k<16;k++){
  V p=east(518+k*8.065,-9.63,.042);
  m.box(p,{7.41,1.786,.37},pale);
  m.box(p+Z*.337,{7.35,1.73,.441},M(TURF,(k%4)?0x374d22:0x633a27));
  fanPalm(m,p,3.031+.203*(k%6));
  for(int j=-6;j<=6;j++)m.orb(p+X*(j*.55)+Z*.632,{.475,.851,.244},M(TURF,(k%7)?0x435326:0x854128),8,4);
 }
 for(int k=0;k<36;k++){
   float x=521.3+3.632*k;
   V p=east(x,-10.37,.38);
   for(int j=0;j<21;j++){
    V c=p+X*(.079*j-.857)+Y*(.251*sinf(k*7.f+j*.51))+Z*(.284+.054f*cosf(j*71.f));
    m.orb(c,V(.091,.063,.076),M(TURF,(k+j)%5?0x5e752e:0xa83837),6,4);
   }
 }
 // Crossing and regulatory arrows. No individual staff figures.
 for(int j=-5;j<=5;j++)m.rect({498.79f+j*.81f,882.74f,.051},X*.446,Y*3.026,white);
 m.rect({500.682,880.394,.054},X*3.376,Y*.267,white);
 for(int k=0;k<6;k++){
  float y=k*16.71f+768.66f;
  cycleSeparator(m,{502.013f+.0064f*(y-769),y,.046},{502.10f+.0064f*(y-769),y+15.96f,.046});
 }
 directionSign(m,{504.79,881.96,.042},X,false);
 directionSign(m,{510.3,885.62,.05},-Y,true);
}
