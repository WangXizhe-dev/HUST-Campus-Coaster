// Water-side railing, not a centre-line feature. See the close-up marked
// 00:12.7 at the playing field and the walk toward the stone bridge.
// Segments are sampled at 1.35 m along the mapped river, in both directions.
void boardwalk(Mesh&b,Mesh&m,Mesh&d,V l,V r,V v,V other,int j){
 V a=l+v*.101f,z=r+other*.101f,u=unit(z-a),n=unit(v+other);
 const u32 lower=M(WOOD,0x723f29),top=M(WOOD,0xa66838),
  upright=M(PAINT,0x995629),slat=M(PAINT,0xcd8421),latch=M(METAL,0x624b31);
 b.beam(l-Z*.18f,r-Z*.18f,.164,.353,lower);
 b.beam(l-Z*.059f,r-Z*.059f,.224,.113,wood);
 m.beam(a+Z*1.083,z+Z*1.083,.113,.082,top);
 m.beam(a+Z*.997,z+Z*.997,.068,.077,upright);
 m.obox(a+Z*.546,u*.085,n*.104,Z*1.067,upright);
 m.obox(a+Z*1.104,u*.145,n*.135,Z*.061,top);
 if(j%2==0){
  b.pole(a+n*.243-Z*1.749,1.47,.126,M(CONCRETE,0x726854),10);
  m.beam(a-Z*.315,a+n*1.124-Z*.315,.211,.19,lower);
 }
 // Alternating edges of the slatted insets. Gaps and thin connecting cables.
 for(int i=0;i<6;i++){
  float rise=.158+i*.137f;V a0=a+Z*rise,z0=z+Z*rise;
  d.beam(a0,z0,.027,.029,latch);
  bool wide=(i==1||i==4);
  float p=wide?.172f:i==2||i==3?.256f:.135f;
  V q0=mixv(a0,z0,p),q1=mixv(a0,z0,1-p);
  m.beam(q0,q1,.049,.121,shade(slat,i%2?.957f:1.014f));
  if(i==0||i==5){
   m.beam(a0+u*.031,a0+u*.198,.041,.139,upright);
   m.beam(z0-u*.031,z0-u*.198,.041,.139,upright);
  }
  for(V q:{q0,q1})d.box(q-n*.032,{.018,.02,.017},latch);
 }
 // Repeat the framing of the narrow aquatic plant rafts seen by the west bank.
 if(j%25<=6&&l.y>900&&l.y<1043&&v.x<0){
  V q=l-v*.51-Z*1.004,e=r-other*.51-Z*1.004;
  V t1=q-v*.954,t2=e-other*.954;
  m.quad(q,e,t2,t1,M(TURF,0x45664c));
  for(int i=0;i<5;i++)m.beam(mixv(q,t1,i*.25),mixv(e,t2,i*.25),.036,.063,M(PAINT,0x76b1a1));
  for(int i=1;i<=5;i++)m.beam(mixv(q,e,i*.2),mixv(t1,t2,i*.2),.044,.063,M(PAINT,0x69a688));
  for(int i=0;i<12;i++){
   V p=mixv(mixv(q,e,((i*5)%13)*.079),mixv(t1,t2,((i*3)%13)*.079),.36f+.27f*sinf(i*5.17f));
   for(int j1=0;j1<6;j1++){
    V ax=polar(j1*2.359+i),ua=ax.perp()*.034;
    V middle=p+Z*(.097+.055*sinf(i+j1))+ax*.056;
    V tip=middle+ax*.167+Z*.076;
    u32 plant=M(TURF,(j1+i)%2?0x72852b:0x405833);
    d.tri(p,middle+ua,middle-ua,plant);d.tri(middle-ua,middle+ua,tip,plant);
   }
  }
 }
 // The pale inflorescences of the river grass form a soft second line behind the walk.
 // Reference 6b1b403c, filmed shortly before winter. These reeds stay stationary.
 bool windflowers=(n.x<0&&l.y>884.f&&l.y<1054.f)||(n.x>0&&l.y>961&&l.y<1061);
 if(windflowers){
  u32 preserve=sr;sr=637811u+j*571;
  V pp=l+n*3.357+Z*.579,qq=r+n*3.352+Z*.579;
  float dense=.618f+.229f*sinf(.133*l.y)+.138f*sinf(.246*l.x-.278*l.y);
  for(int k=0;k<35;k++){
   V root=mixv(pp,qq,rn())+n*rr(-.29,.56)-Z*.29;
   float length=dense*rr(1.15,2.71);
   V a=polar(rr(-2.,1.42),rr(.07,.379));
   V top=root+Z*length+a;
   u32 reed=M(PAINT,choose({0xc5a764,0x988142,0xab8037,0x8a8928,0xb89447,0xb4a964}));
   V lateral=polar(rr(0.f,tau),.028);
   d.tri(root-lateral,root+lateral,top,reed);
   for(int i=0;i<3;i++){
    V side=polar(i*2.1f+k,.315),ma=side.perp()*.118;
    V b0=mixv(root,top,.232f+.07f*i),b1=b0+Z*(length*.33f)+side*.48;
    d.tri(b0,b1+ma,b1-ma,shade(reed,.788f));
    d.tri(b1-ma,b1+ma,b1+side-Z*(length*.151),reed);
   }
   if(k%2==0)continue;
   V co=a*.78+Z*rr(.25,.48);
   u32 pale=M(CLOTH,choose({0xfae6c2,0xe3ca9e,0xe1d1ad,0xe7dbc4,0xffebbf}));
   V mid=top+co*.51;
   for(V q0:{u*.036,v*.032}){
    m.tri(top,mid-q0,mid+q0,pale);
    m.tri(mid+q0,mid-q0,top+co,pale);
   }
  }
  sr=preserve;
 }
}
