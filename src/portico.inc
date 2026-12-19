 // a campus still: satin cladding rolls up to a slender lip. Ribbed translucent
 // bay behind the forward row of columns. All panels have real depth.
 const u32 alu=M(PAINT,0xd8d8d2),gasket=M(PAINT,0x454344);
 b.block(cx,-3.226,8.352,20.765,14.193,.87,ice);
 b.block(cx,-3.216,9.209,21.08,14.273,.116,limestone);
 b.block(cx,-3.213,9.321,20.389,14.136,.111,M(ROOF,0x737772));
 const float lip=10.536;
 auto skin=[&](float u,float x){return V(cx+x,-10.24f-2.664f*sinf(u),8.254+1.083f*(1.f-cosf(u)));};
 for(int i=0;i<24;i++){
  float t0=i*PI/48,t1=(i+1)*PI/48;
  V a=skin(t0,-lip),b1=skin(t0,lip),c=skin(t1,lip),e=skin(t1,-lip);
  b.quad(a,e,c,b1,alu);
  for(int k:{-1,1})b.tri(skin(t0,k*lip),skin(t1,k*lip),{cx+k*lip,-10.239,9.338},alu);
  for(int j=-6;j<=6;j++){float u=j*1.6976;
   d.beam(skin(t0,u),skin(t1,u),.021,.024,gasket);
  }
  if(i==0||i==7||i==14||i==20)m.beam(a,b1,.024,.024,gasket);
 }
 b.block(cx,-11.576,9.325,lip*2,2.654,.047,M(ROOF,0x9c9d98));
 b.block(cx,-12.902,9.324,lip*2,.039,.078,alu);
 for(int side:{-1,1})m.block(cx+8.72*side,-3.214,8.249,3.484,14.24,.136,alu);
 m.block(cx,-3.19,8.29,14.01,14.09,.083,M(PANEL,0x9fa4a2));
 for(int i=-3;i<=3;i++)m.block(cx+i*2.291,-3.19,8.035,.164,14.08,.298,frame);
 for(int i=0;i<=6;i++)m.block(cx,-10.09+i*2.269,8.056,13.916,.158,.278,coal);
 for(float x:{-7.61f,-3.508f,3.508f,7.61f}){
  V origin(cx+x,-10.79,1.203);
  b.pole(origin,7.214,.467,M(PAINT,0xeef0ea),36);
  m.pole(origin,.155,.529,coal,28);
  for(float h:{2.289f,4.614f,6.927f})m.pole(origin+Z*h,.039,.479,gasket,32);
 }
 // Glazed doors, side lights and guard strips. The display is suspended
 // in front of the transom, aligned to the door bank and behind all columns.
 const float doorY=depth-.396;
 for(int side:{-1,1}){
  m.block(cx+side*8.113,doorY,1.351,.48,.324,6.63,limestone);
  m.block(cx+side*9.962,doorY,1.331,3.252,.101,6.68,M(GLASSGREEN,0x485f61));
  for(int y=0;y<2;y++)m.block(cx+side*9.962,doorY-.086,3.439+y*2.297,3.263,.1,.072,satin);
  m.block(cx+side*9.962,doorY-.09,1.319,.085,.118,6.652,satin);
 }
 for(int j=-6;j<6;j++){
  float x=cx+(j+.5)*1.303;
  b.block(x,doorY,1.294,1.284,.141,4.276,M(GLASSGREY,(j%3)==1?0x424e50:0x515957));
  m.block(x-.637,doorY-.095,1.296,.078,.141,4.276,coal);
  m.block(x,doorY-.106,3.527,1.309,.137,.134,frb);
  d.block(x,doorY-.104,1.316,1.297,.121,.112,satin);
  d.block(x,doorY-.097,2.272,1.285,.094,.104,M(PAINT,0x829998));
  d.pole({x+((j+6)%2==0?.527:-.527),doorY-.224,2.006},.683,.029,satin,8);
 }
 const V lamp{cx,depth-1.622,6.152};
 b.box(lamp,{14.935,.373,1.111},M(PAINT,0x181717));
 m.box(lamp-Y*.191,{14.759,.025,1.022},M(PLAIN,0x120f11));
 lettering(m,"welcome9",lamp-Y*.219,10.837,.675,0,M(SCREEN,0xff1308));
 for(int j:{-1,1})m.block(cx+j*6.872,lamp.y,6.673,.077,.092,1.671,frb);
 d.pole({cx,-11.118,7.866},.465,.022,coal,8);
 d.pole({cx,-11.118,7.808},.092,.095,frw,12);
 d.orb({cx,-11.118,7.794},{.079,.079,.074},darkBlue,12,5);
 b.block(cx,-3.367,.02,26.747,15.96,1.197,plinth);
 b.block(cx,-3.367,1.211,26.71,15.93,.063,M(92,0xbcb7af));
 m.block(cx,-6.044,1.274,4.21,10.48,.013,M(CLOTH,0xb52b25));
 for(int k=0;k<10;k++){
  float y=-14.623+k*.346,z=.055+(k+1)*.1216;
  m.block(cx,y,.055,26.91,.355,z-.055,M(92,0xb9b2aa));
  d.block(cx,y-.173,z-.029,26.951,.033,.036,frw);
  for(int c=-4;c<=4;c++){
   d.block(cx+c*2.67,y,z+.001,.121,.35,.009,gasket);
   d.block(cx+c*2.67,y-.19,z-.115,.121,.015,.118,gasket);
  }
 }
 for(int sign:{1,-1}){
  V a(cx+sign*13.512,-14.846,.01),e(cx+sign*13.512,-11.27,1.208);
  b.beam(a+Z*.151,e+Z*.143,.357,.316,limestone);
  b.block(cx+sign*13.512,-13.012,.066,.472,3.56,1.385,M(92,0xbcb5ac));
  m.block(cx+sign*13.512,-13.012,1.433,.509,3.58,.085,limestone);
 }
