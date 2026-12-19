void meadow(Parts&o){
 ifstream f("road3d.dat");int n;f>>n;vector<V>r(n),right(n);for(auto&v:r)f>>v.x>>v.y>>v.z;
 for(int i=0;i<n;i++)right[i]=unit((r[min(i+1,n-1)]-r[max(0,i-1)]).xy()).perp();
 canvas(o,{1377.3,772.1,0},.48);canvas(o,{1438.3,776.65,0},-.23);
 for(int i=1;i<n;i++){
  V a=r[i-1],b=r[i];if(i<17&&a.y>845)continue;auto&m=o.at(b,1160);
  V u=unit((b-a).xy()),t=u.perp(),t0=right[i-1],t1=right[i];
  const float w0=4.82f;
  m.quad(a-t0*w0,b-t1*w0,b+t1*w0,a+t0*w0,M(ASPH,0x6d6b64));
  if(i%18<11)m.beam(a+Z*.017,b+Z*.017,.121,.022,paint);
  for(int j:{-1,1}){
   V A=a+j*t0*(w0-.06f),B=b+j*t1*(w0-.06f);
   bool shore=(a.y<789&&a.y>638&&a.x<1324);
   if(!shore&&!(a.x>1469&&a.y>838)){
    float rise=clamp((a.z-.08f)*.6f,0.f,1.f);
    float tp=j>0?7.1f:4.3f;
    V C=B.height(-.065)+t1*j*tp,D=A.height(-.065)+t0*j*tp;
    auto mat=j<0&&a.z>1.51f&&a.y>784?M(PAVE,0xb9b2a9):M(GRASS,0x82913d);
    m.quad(A,B,C,D,mat);
    m.beam(A+Z*.044-u*.055,B+Z*.044+u*.055,.21,.146,pale);
   }
   m.beam(A-t0*j*.35+Z*.015,B-t1*j*.35+Z*.015,.104,.021,paint);
   if(j==1&&i%48==18&&a.y>781)lamp(m,A+t*.61f,-t,6.6);
  }
 }
}
