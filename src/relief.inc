 // Unpainted continuous marble surface, see marble.py. Wrist and coat lofts remain separate.
 {
  ifstream f("relief.dat",ios::binary);
  auto one=[&](){int w;f.read((char*)&w,sizeof(w));if(!f)abort();return w;};
  int parts=one();
  for(int j=0;j<parts;j++){
   int s=one(),w=one(),sign=one(),seal=one();
   if(s>1000||w>1000||s<2||w<2)abort();
   struct Point {V p,n;float ao;};
   static_assert(sizeof(Point)==28);
   vector<Point> a(w*s);f.read((char*)a.data(),a.size()*sizeof(Point));if(!f)abort();
   uint start=m.v.size();
   for(auto const& v:a)m.vert(v.p,v.n,stone,v.p.x+.31f*v.p.y,v.p.z,v.ao);
   for(int k=0;k<s-1;k++)for(int l=0;l<w;l++){
    int a=start+w*k+l,r=start+w*k+(l+1)%w;
    if(sign>0)m.qidx(a,r,r+w,a+w);else m.qidx(a,a+w,r+w,r);
   }
   for(int k=1;seal&&k<w-1;k++){
    int end=(s-1)*w;
    for(int v:{0,end}){
     int a1=v+k,a2=v+k+1;
     if((sign==1)^(v==end))swap(a1,a2);
     m.tri(a[v].p,a[a1].p,a[a2].p,stone);
    }
   }
  }
 }
