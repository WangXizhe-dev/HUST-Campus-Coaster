// West pond stepping stones, from both the side close-up and the mirrored photograph.
// Flat round granite treads on narrower square posts. No continuous walkway under them.
void stones(Trio&t){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 V knots[]={{224.16,329.617},{222.88,331.58},{221.3,333.543},{221.46,335.391},{219.1,336.61},{216.55,337.93},{214.89,340.29},{214.59,345.7}};
 u32 stone=M(91,0x72695a),moist=M(SAND,0x554f44),cap=M(91,0xbeae95);
 vector<V>disks;
 for(int i=0;i<7;i++){
  int n=max(1,int(round(dist(knots[i],knots[i+1])/.768)));
  for(int j=0;j<n;j++){
   V v=mixv(knots[i],knots[i+1],float(j)/n);
   v.z=.579f-.298f*smooth((v.y-339.f)/6);
   disks.push_back(v);
   b.obox(v-Z*.789,X*.233,Y*.253,Z*1.389,moist);
   m.frustum(v-Z*.296,v-Z*.093,.142,.307,stone,15);
   m.pole(v-Z*.126,.105,.379,stone,20);
   m.pole(v-Z*.022,.022,.368,cap,20);
  }
 }
 for(int i=0;i+3<disks.size();i+=3){
  V p=disks[i]+X*.041-Z*.165,q=disks[i+3]+X*.069-Z*.155;
  vector<V> rope;
  for(int j=0;j<=12;j++){
   float f=j/12.f;
   rope.push_back(mixv(p,q,f)-Z*(f*(1.f-f)*.971));
  }
  d.curve(rope,.013,M(LEATHER,0x949181),5);
 }
}
void shortRail(Trio&t,V a,V b){
 auto&m=t.m;auto&d=t.d;
 float length=dist(a,b);
 int n=max(1,int(round(length/2.347f)));
 V dir=unit(b-a),front=dir.perp();
 for(float z:{.077f,.621f})m.beam(a+Z*z,b+Z*z,.133,.137,pearl);
 for(int j=0;j<=n;j++){
  V p=mixv(a,b,j/(float)n);
  m.box(p+Z*.386,{.162,.158,.769},pearl);
  m.box(p+Z*.748,{.184,.186,.102},pearl);
  m.orb(p+Z*.833,V(.081),pearl,10,7);
  if(j==n)continue;
  V mid=p+dir*(length/(2*n))+Z*.35;
  for(float k:{-1.f,1.f})for(float s:{-1.f,1.f}){
   m.beam(mid+dir*(.338*k),mid+Z*(.198*s),.042,.043,pearl);
   d.beam(mid+dir*(.205*k),mid+Z*(.124*s),.032,.032,pearl);
  }
 }
}
