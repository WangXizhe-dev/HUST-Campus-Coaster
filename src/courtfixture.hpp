// Fixed bronze at the centre of the block, visible in the two oblique views,
// BV13S4y1q78B 00:14.26, 69807a 00:24.00 and 6b06778 #3.
// Coordinates are local to the campus architecture. No animation/bone transforms.
void squareMonument(Trio&t,V p){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 baseStone=M(92,0xc2a99a),edge=M(92,0x3d3b38),stone=M(SLAB,0xb7a797);
 b.box(p+Z*.061,{6.51,6.14,.143},stone);
 b.box(p+Z*.134,{5.981,5.755,.028},edge);
 b.box(p+Z*.166,{5.69,5.488,.05},stone);
 b.box(p+Z*.236,{3.291,3.271,.113},baseStone);
 b.box(p+Z*1.105,{2.477,2.392,1.639},baseStone);
 b.box(p+Z*1.958,{2.612,2.616,.159},edge);
 b.box(p+Z*2.117,{2.721,2.669,.177},shade(edge,.751));
 b.box(p+Z*2.221,{2.581,2.537,.059},edge);
 for(int j:{-1,1}){
  m.box(p+X*(1.24*j)+Z*1.106,{.019,2.194,1.516},shade(baseStone,.955));
  m.box(p+Y*(1.197*j)+Z*1.117,{2.262,.012,1.492},shade(baseStone,.969));
  for(float a:{-.707f,.707f})m.box(p+Y*1.19f*j+Z*(1.108+a),{2.401,.021,.022},shade(baseStone,.68));
  m.box(p+Z*.241+Y*(1.683*j),{1.541,.129,.089},edge);
 }
 const u32 patina=M(METAL,0x3e5149),ridge=M(METAL,0x627368),hollow=M(METAL,0x2e3f3d);
 b.orb(p+Z*2.291,{.911,.796,.122},hollow,19,5);
 struct Profile {float z,w,d,y;};
 Profile cast[]={{2.261,.804,.652,-.001},{2.362,.832,.636,-.018},{2.514,.77,.537,-.024},
 {2.948,.68,.496,.038},{3.223,.614,.448,.014},{3.68,.586,.45,.004},{4.091,.586,.41,.012},
 {4.381,.735,.408,-.013},{4.717,.846,.421,.009},{4.866,.716,.397,.022},
 {5.032,.43,.308,-.017},{5.163,.249,.221,-.056}};
 auto form=[&](int k,float theta){
  auto a=cast[k];
  float s=theta+.164f*cosf(a.z*1.91f);
  float f=1+.059f*sinf(11*s)+.038f*cosf(17*s+.4f*a.z)+.016f*sinf(5.122f*a.z+8*s);
  return p+V(sinf(theta)*a.w*f,-cosf(theta)*a.d*f+a.y,a.z+.02f*sinf(theta*5.f));
 };
 for(int l=0;l<56;l++){
  float a=tau*l/56,h=tau*(l+1)/56;
  for(int k=1;k<12;k++){
   float c=sinf(11*(a+.164f*cosf(cast[k].z*1.91f)));
   b.quad(form(k-1,a),form(k-1,h),form(k,h),form(k,a),shade(patina,.97f+.126f*c));
  }
 }
 for(int j:{-1,1}){
  // Monument sleeves, hem, placket and weathered folds.
  b.oval(p+V(.59*j,0,4.881),p+V(.813*j,-.135,3.324),.301,.368,patina,16,10);
  b.oval(p+V(.778*j,-.03,3.666),p+V(.171*j,-.548,4.728),.32,.369,patina,17,9);
  b.oval(p+V(.66*j,-.134,4.746),p+V(.326*j,-.516,4.563),.293,.227,patina,14,7);
  m.oval(p+V(.434*j,-.38,4.463),p+V(.161*j,-.592,4.662),.213,.182,hollow,14,6);
  for(int k=0;k<4;k++){
   float dd=.062f*k;
   vector<V> r={p+V(j*(.254+dd),-.538,4.715),p+V(j*(.42+dd),-.566,4.362-dd),p+V(j*(.693+dd),-.478,3.82-dd),p+V(j*(.876+dd),-.264,3.606-dd)};
   m.curve(r,k==2?.024:.016,k%2?ridge:hollow,6);
  }
  for(int k=0;k<3;k++){
   vector<V> v;
   for(int l=0;l<8;l++)v.push_back(form(l,j*(.094f+.386f*k+.107f*sinf(l*.85f))));
   m.curve(v,k==0?.027:.019,ridge,6);
  }
  m.orb(p+V(.109*j,-.652,4.611+.026*j),{.185,.147,.124},ridge,11,6);
  m.curve({p+V(.388*j,-.184,5.037),p+V(.317*j,-.348,4.923),p+V(.071*j,-.427,4.718)},.035,ridge,7);
  m.orb(p+V(.211*j,-.243,5.388),{.082,.069,.103},patina,9,6);
 }
 b.oval(p+V(0,.022,4.952),p+V(0,-.114,5.447),.217,.197,patina,15,8);
 b.orb(p+V(0,-.142,5.399),{.239,.223,.318},patina,18,11);
 m.orb(p+V(0,-.05,5.552),{.254,.248,.211},hollow,16,9);
 m.orb(p+V(0,.037,5.754),{.137,.142,.122},patina,13,7);
 m.oval(p+V(0,-.313,5.327),p+V(0,-.457,4.867),.133,.124,hollow,12,8);
 m.orb(p+V(0,-.348,5.388),{.061,.073,.089},ridge,10,6);
 for(int k=-2;k<=2;k++)
   d.curve({p+V(.05*k,-.417,5.228),p+V(.041*k,-.493,5.08),p+V(.019*k,-.469,4.884)},.014,patina,5);
}
