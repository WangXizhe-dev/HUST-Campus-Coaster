#pragma once
namespace JoinRail {
void hoops(Mesh&m,Mesh&d,V a,V b){
 V u=unit(b-a),v=u.perp();
 u32 w=M(PAINT,0xeeeede),yellow=M(PAINT,0xd9a23a),gray=M(METAL,0x918f89);
 m.beam(a+Z*.015,b+Z*.015,.128,.018,M(PAINT,0xe7e5de));
 m.beam(a+Z*.126,b+Z*.126,.054,.042,w);
 m.obox(a+Z*.053,u*.256,v*.402,Z*.107,yellow);
 m.obox(a+Z*.323,u*.064,v*.074,Z*.627,w);
 d.obox(a+Z*.516,u*.068,v*.079,Z*.137,gray);
 int n=max(1,int(roundf(len(b-a)/.253f)));
 float width=len(b-a)/n;
 for(int i=0;i<n;i++){
  V q=mixv(a,b,(i+.5f)/n)+Z*.565;
  float rad=min(.111f,.426f*width);
  for(int j:{-1,1})m.obox(q+u*(rad*j)-Z*.222,u*.026,v*.027,Z*.465,w);
  m.ring(q,u,Z,rad,.014,w,6,4,0,PI);
 }
}
}
