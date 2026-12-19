namespace JoinLamps {
const u32 w=M(PAINT,0xe8e6dd);
void fixture(Mesh&m,V c,V dir,float ht){
 V head=c+Z*ht;
 m.frustum(c,head,.106,.059,w,9);
 m.pole(c,.47,.141,w,10);
 V last=head;
 for(int i=1;i<=9;i++){
  float a=i*1.408f/9;
  V next=head+dir*(1.441f*(1-cosf(a)))+Z*(1.57f*sinf(a));
  m.tube(last,next,.051,w,7);last=next;
 }
 V tip=last+dir*1.096+Z*.164;
 m.tube(last,tip,.047,w,7);
 m.tube(head-Z*.103,tip-dir*.69,.021,w,6);
 m.orb(tip,{.536,.188,.094},M(ENAMEL,0xbcbab1),12,6,dir,dir.perp(),Z);
 m.orb(tip-Z*.066,{.433,.17,.041},M(PLASTER,0xefeee7),11,5,dir,dir.perp(),Z);
}

}
