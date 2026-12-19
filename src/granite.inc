// Two views of the same memorial in the walk-through, 33.9..38.1.
// Plan scale is constrained by the common garden paths, not a ground survey.
void memorial(Parts&out){
 Trio t(out,monument.p);t.set(monument);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 body=M(91,0xcaaea6),rim=M(91,0xdbc3bc),joint=M(91,0x875958),flr=M(92,0xbbaea7);
 const float h=.688f;
 b.pole(O,h,10.025,flr,160);
 m.pole(Z*(h-.013f),.084,5.118,joint,116);
 b.pole(Z*(h+.035),.321,5.025,body,116);
 m.pole(Z*(h+.341),.067,5.055,rim,116);
 for(int k=0;k<16;k++){
  V dir=polar(k*PI/8+deg*6);
  m.beam(dir*5.11f+Z*(h+.004),dir*9.98f+Z*(h+.004),.216,.013,joint);
 }
 auto band=[&](float ra,float outer,float f,float g,float z,float H,u32 side,u32 top){
  int n=ceilf((g-f)*ra/.412);
  for(int j=0;j<n;j++){
   V x=polar(mixf(f,g,j/(float)n)),y=polar(mixf(f,g,(j+1.f)/n));
   V v=x*ra+Z*z,w=y*ra+Z*z,o=x*outer+Z*z,p=y*outer+Z*z,u=Z*H;
   b.quad(o,p,p+u,o+u,side);
   m.quad(w,v,v+u,w+u,side);
   m.quad(v+u,o+u,p+u,w+u,top);
   if(!j)m.quad(v,o,o+u,v+u,side);
   if(j==n-1)m.quad(p,w,w+u,p+u,side);
  }
 };
 // Leave the already mapped paths clear.
 vector<float> a={29*deg,PI*.5f,142*deg,PI*1.50f};
 for(int i=0;i<a.size();i++){
  float start=a[i],end=i==3?a[0]+tau:a[i+1],f=start+.141f,g=end-.141f;
  band(9.642,10.108,f,g,0,h+.465,body,rim);
  band(9.621,10.132,f,g,h+.461,.063,body,rim);
  band(9.351,9.499,f,g,h-.008,.021,joint,joint);
  band(10.683,10.786,f,g,0,.184,flr,rim);
  for(float r=f+.027;r<g;r+=.038){
   V q=polar(r,rr(10.305,10.479),rr(.373,.47));
   m.orb(q,V(.377,.387,rr(.374,.51)),M(TURF,choose({0x446227,0x5e782d,0x435125,0x55691b})),10,5);
  }
  t.set(monument.then(Transform(O,start+PI*.5f)));
  for(int k=0;k<4;k++){
   float l=10.899f-.338*k;
   m.block(0,-l,k*h*.25,2.852,.413,h*.25+.002,flr);
   m.block(0,-l-.166,(k+1)*h*.25-.043,2.859,.101,.044,rim);
   for(int s:{-1,1}){
    m.block(s*1.609,-l,.005,.405,.364,h+.46,body);
    m.block(s*1.609,-l,h+.46,.441,.364,.062,rim);
   }
  }
  t.set(monument);
 }
 for(int j=0;j<4;j++){
  V p=polar((j*90+60)*deg,12.16,0);
  m.box(p+Z*.164,{.562,.557,.376},rim);
  m.pole(p+Z*.32,2.103,.043,M(METAL,0x504a34),9);
  m.pole(p+Z*2.335,.147,.093,frg);
  m.orb(p+Z*2.657,V(.238),M(PAINT,0xf8faf3),17,10);
 }
 t.set(monument.then(Transform(O,PI*.25)));
 float z0=h+.405f,z1=13.561f;
 // Stone fins are splayed only below. Their narrower inner edges frame the inscription.
 for(float side:{1.f,-1.f})for(float depth:{1.f,-1.f}){
  auto vertex=[&](float r,int u,int v){
   float x=side*mixf(3.063,.391,r)+u*mixf(.815,.126,r),y=depth*mixf(2.146,.283,r)+v*mixf(1.108,.202,r);
   return V(x,y,mixf(z0,z1,r));
  };
  for(int i=0;i<10;i++){
   V lo[4],hi[4];
   for(int j=0;j<4;j++){int u=(j==1||j==2)?1:-1,v=j<2?-1:1;
    lo[j]=vertex(i*.1f,u,v);hi[j]=vertex((i+1)*.1f,u,v);}
   for(int j=0;j<4;j++){
    int n=(j+1)%4;b.quad(lo[j],lo[n],hi[n],hi[j],shade(body,rr(.991,1.012)));
    d.beam(lo[j],lo[n],.012,.015,shade(body,.678));
   }
  }
  // Solid webs along the inside of the two tapering walls.
  for(int j=0;j<10;j++){
   V f=vertex(j*.1,-side,-depth),g=vertex((j+1)*.1,-side,-depth);
   b.quad(f,g,g.height(g.z)-Y*g.y,f-Y*f.y,body);
   f=vertex(j*.1,side,-depth);g=vertex((j+1)*.1,side,-depth);
   m.quad(g,f,f-Y*f.y,g-Y*g.y,body);
  }
 }
 V orb(0,0,14.319);
 b.orb(orb,V(1.051),M(CHROME,0xd2d2d3),60,36);
 m.pole(Z*13.333,.093,.566,frg,21);
 for(int j=0;j<4;j++){
  float z=5.20+j*1.145;
  float k=(z-z0)/(z1-z0),x=mixf(3.22,.43,k),y=mixf(2.527,.397,k);
  for(int n=0;n<34;n++){
   auto pt=[&](int q){float w=(q/17.f-1.f);return V(x*w,y+x*.339*(1-w*w),z);};
   V u=pt(n),v=pt(n+1),a=u*.933,b1=v*.933;
   a.z=b1.z=z+.761f;
   V offset=-Y*.304;
   m.quad(v,u,a,b1,body);m.quad(u+offset,v+offset,b1+offset,a+offset,body);
   m.quad(a,a+offset,b1+offset,b1,rim);
   m.quad(v+offset,u+offset,u,v,shade(body,.872));
  }
 }
 m.block(0,-1.115,4.843,2.97,1.46,5.975,body);
 m.block(0,-1.961,4.816,2.152,.407,6.046,rim);
 m.block(0,-2.176,4.885,2.001,.038,5.906,M(91,0xb69992));
 for(float s:{-1.f,1.f}){
  m.block(s*1.016,-2.194,4.816,.083,.067,6.045,rim);
  m.block(0,-2.196,7.789+s*2.967,2.117,.079,.096,rim);
 }
 lettering(m,"mon",{.039,-2.196,7.84},.537,5.453,.023,M(PAINT,0x982b39));
 t.reset();
}
