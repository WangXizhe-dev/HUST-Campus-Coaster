 // Smooth stone through the palm, knuckles, thumb and wrist.
 {
  ifstream f("hand.dat",ios::binary);int count,nFaces;
  f.read((char*)&count,4);f.read((char*)&nFaces,4);
  if(!f||count<8||count>150000||nFaces>150000)abort();
  vector<V> data(2*count);vector<unsigned int> quads(4*nFaces);
  f.read((char*)data.data(),data.size()*12);f.read((char*)quads.data(),quads.size()*4);
  if(!f)abort();
  uint u=m.v.size();
  for(int i=0;i<count;i++){
   V p=data[2*i];m.vert(p,data[2*i+1],stone,p.x,p.z);
  }
  for(int i=0;i<nFaces;i++){
   auto *p=&quads[4*i];m.qidx(u+p[0],u+p[1],u+p[2],u+p[3]);
  }
 }
