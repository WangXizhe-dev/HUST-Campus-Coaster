#include "park.hpp"
#include "lakeplatform.inc"
// 镜湖。True sixfold and fourfold roof constructions with concave taper in plan, bell curve rafters and upturned ridges.
u32 vermilion=M(PAINT,0x9d3124), rosewood=M(PAINT,0x82251a),lacquer=M(PAINT,0xb13924),jadework=M(PAINT,0x436d57),goldleaf=M(GOLD,0xdf9d3a);
u32 glaze=M(GLAZE,0xbd5727), fired=M(ENAMEL,0xca5c1e),shadeTile=M(ENAMEL,0x8d3d0c);
void pavilion(Parts&out,V p,bool west){
 Trio t(out,p,545,142);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 int n=west?4:6;
 float R=west?5.451:5.872;float start=west?49.1f*deg:-11.371f*deg;
 float angle=PI/n, h=west?3.837:4.352, r=west?3.16f:3.21f;
 float floor=.366f;float crown=h+2.34;
 Transform tx(p+Z*(west?.32:.131),start);
 t.set(tx);
 vector<V>floorplan;
 for(int i=0;i<n;i++)floorplan.push_back(polar(i*tau/n,west?4.713:4.248));
 deck(t,floorplan,floor,.212, M(92,0xc3b49f),M(SAND,0x786658));
 for(int i=0;i<n;i++){
  float a=i*tau/n;
  V pt=polar(a,r);
  V pad=pt*(west?1.287f:1.147f);
  b.box(pad-Z*.51,V(.317,.357,1.391),M(SAND,0x776355));
  m.box(pad+Z*.088,V(.471,.464,.154),M(SAND,0x807060));
  m.beam(pad+Z*.095,polar(a+tau/n,len(pad),.095),.237,.203,M(SAND,0x705f54));
  m.block(pt.x,pt.y,.344,.437,.444,.206,rosewood);
  b.pole(pt+Z*.296,h-.11,.179,vermilion,24);
  m.pole(pt+Z*.342,.044,.211,rosewood,24);
  for(float z:{.405f,h-.72f,h-.11f})m.ring(pt+Z*z,X,Y,.18,.009,rosewood,23,6);
  V ax=polar(a);
  b.beam(ax*(r-.202)+Z*(h-.24),ax*(R-.993)+Z*(h+.201),.348,.409,M(PAINT,0xcc8426));
  for(int j=0;j<3;j++){
   V v=ax*(r+.34+j*.244)+Z*(h-.286+.125*j);
   m.obox(v,ax*(.655+j*.1),ax.perp()*(.351+.063*j),Z*.146,fired);
  }
 }
 // Lacquered soffit with polygonal rings
 for(int j=0;j<9;j++){
  float d0=r*(j+.9)/9;
  for(int i=0;i<n;i++){
   float a=i*tau/n;
   float z=h+.071f+(r-d0)*.145f;
   m.beam(polar(a,d0,z),polar(a+tau/n,d0,z),.297,.126,j%4?rosewood:goldleaf);
  }
 }
 for(int i=0;i<n;i++){
  float ang=i*tau/n+angle;
  // Transform from local facade (front -Y) into the roof plane
  Transform face=tx.then(Transform(O,ang+PI*.5f));
  t.set(face);
  float depth=r*cosf(angle),span=2*r*sinf(angle);
  b.block(0,-depth,h-.979,span,.238,.255,rosewood);
  b.block(0,-depth,h-.743,span,.156,.501,west?M(PAINT,0xddd9b7):jadework);
  // Rectangular fretwork below the beam, with painted blue ends and a cream lozenge panel.
  if(west)for(int j:{-1,1}){
   m.block(j*(span*.5-.39),-depth-.085,h-.731,.427,.035,.476,M(PAINT,0x2e547a));
   m.block(j*.612,-depth-.1,h-.717,.029,.032,.464,frg);
   for(int k=0;k<3;k++){
    V peak(j*(.87f+k*.306f),-depth-.104,h-.481f);
    for(float u:{-1.f,1.f})for(float r:{-1.f,1.f})
     d.beam(peak+X*(u*.208f),peak+Z*(r*.204f),.026,.024,rosewood,Y);
   }
  }
  int nf=west?13:9;
  float step=(span-.324f)/nf;
  for(int j=0;j<nf;j++){
   V q((j+.5f-nf*.5f)*step,-depth-.088,h-1.13f);
   for(float u:{-1.f,1.f}){
    m.beam(q+X*(u*step*.498),q+X*(u*step*.498)+Z*.155,.037,.044,rosewood);
    m.beam(q+Z*(u*.101),q+Z*(u*.101)+X*(u*step*.529),.037,.039,rosewood);
    m.beam(q-X*(u*.089),q-X*(u*.089)+Z*(u*.098),.037,.042,rosewood);
   }
   m.beam(q-X*.108,q+X*.107,.037,.045,rosewood);
   m.beam(q-X*(step*.508)-Z*.168,q+X*(step*.508)-Z*.168,.082,.062,rosewood);
  }
  b.block(0,-depth,h-.279,span,.307,.403,rosewood);
  m.block(0,-depth,h-.962,span,.296,.082,lacquer);
  m.block(0,-depth,h+.033,span,.363,.102,lacquer);
  for(int s:{-1,1}){
   V corner(s*span*.5,-depth,h-.973);
   for(int k=0;k<=2;k++){
    V left=corner-X*(s*(.195+.084*k)),right=corner-X*(s*(.649+.094*k));
    m.beam(left-Z*(.419+.048*k),right,.024,.026,rosewood);
    d.ring(mixv(left-Z*(.419+.048*k),right,.47f),X,Z,.164,.015,rosewood,20,4);
   }
  }
  if(!west&&i==0){
   V q(0,-depth-.171,h-.502);
   m.box(q,{2.463,.112,.64},M(PAINT,0x18191b));
   for(int s:{-1,1}){
    d.box(q+V(0,-.073,s*.301),{2.457,.046,.024},M(GOLD,0xaf813e));
    d.box(q+V(s*1.207,-.073,0),{.024,.046,.618},M(GOLD,0xaf813e));
    d.box(q+V(s*.935,-.078,0),{.021,.027,.398},frg);
   }
   lettering(m,"zwt",q-Y*.071,1.374,.39,.031,M(GOLD,0xf4dcaa));
  }
  if((west&&i!=0)||(!west&&i!=2&&i!=3)){
   float l=span-.294;
   m.block(0,-depth-.111,floor+.349,l,.448,.092,rosewood);
   for(int j=-2;j<=2;j++){
    m.block(j*l*.192,-depth-.087,floor,.079,.315,.361,vermilion);
    m.block(j*l*.192,-depth-.087,floor+.288,.122,.355,.061,vermilion);
   }
   V hand(0,-depth-.545,floor+.874),lower(0,-depth-.275,floor+.377);
   m.beam(hand-X*l*.538,hand+X*l*.538,.139,.083,rosewood);
   for(int j=0;j<=18;j++){
    V v=X*((j/18.f-.5f)*l);
    V a=hand+v*1.06f,b=lower+v;
    V last=a;
    for(int k=1;k<=5;k++){
     float f=k*.2f;
     V pt=mixv(a,b,f)-Y*(sinf(f*PI)*.041f);
     m.beam(last,pt,.052,.057,rosewood,X);
     last=pt;
    }
   }
  }
  // Radial, fired clay tiles run downslope, each triangular panel follows a catenary at the eave
  auto S=[&](float a,float u){
   float curve=u*u,w=R*sinf(angle);
   float eave=R*cosf(angle);
   float inset=(west?.398:.557)*(1-curve)*a*a;
   float z=h+.237+2.118*powf(1.f-a,2.19f)+(.38*curve+.211*curve*curve)*powf(a,2.9f);
   return V(a*u*w,-a*eave+inset,z);
  };
  int num=west?40:32;
  for(int j=0;j<num;j++){
   float u=j*2.f/num-1,v=u+2.f/num;
   u32 color=shade(glaze,rr(.878,1.083));
   for(int k=0;k<16;k++){
    float a=k/16.f,q=a+.0625f;
    V f=S(a,u),g=S(a,v),l=S(q,v),z=S(q,u);
    if(k==0)b.tri(f,z,l,color);
    else b.quad(f,z,l,g,color);
    if(k>0)m.quad(f-Z*.165,g-Z*.165,l-Z*.165,z-Z*.165,shadeTile);
   }
   V a=S(1,u),q=S(1,v);
   b.quad(a-Z*.192,q-Z*.192,q,a,fired);
   V ax=unit(a-S(.902,u));
   u32 tile=shade(fired,rr(.87,1.096));
   for(int k=0;k<13;k++){
    float q=max(.151f,.176f+k*.06338f),z=q+.06338f;
    V x0=S(q,u),x1=S(min(1.f,z),u);
    float r0=.009f+.044f*q;
    m.frustum(x0-Z*.003f,x1+unit(x1-x0)*.004,r0,r0+.003,tile,6,0);
    if(k%2==0)d.tube(x0,x0+unit(x1-x0)*.012,r0+.009,shadeTile,7,0);
   }
   m.tube(a-ax*.102,a+ax*.067,.057,tile,9);
   d.tube(a+ax*.068,a+ax*.081,.043,shadeTile,9);
   d.orb(a+ax*.077,V(.023),fired,7,5);
   m.beam(S(.72,u)-Z*.219,a-Z*.222,.105,.125,j%2==0?shadeTile:fired);
   d.obox(a-Z*.228,unit(q-a)*.089,ax*.082,Z*.105,M(PAINT,0xe7b451));
  }
  vector<V> line;
  for(int k=0;k<=32;k++)line.push_back(S(k/32.f,1)+Z*.086);
  V tip=line.back();V ray=unit(tip.xy());
  line.push_back(tip+ray*.055+Z*.154);
  line.push_back(tip+ray*.076+Z*.278);
  b.curve(line,.097,shade(fired,.97),11);
  m.orb(line.back(),{.075,.075,.101},fired,12,7);
  for(V&x:line)x+=Z*.069;
  m.curve(line,.044,glaze,7);
 }
 t.set(tx);
 // Finial
 float z0=h+2.217;
 b.pole(Z*z0,1.098,.084,goldleaf,16);
 for(auto o:vector<V>{{.297,.22,.163},{.231,.236,.433},{.171,.185,.714},{.106,.146,.97}}){
  m.orb(Z*(z0+o.z),{o.x,o.x,o.y},shade(fired,1.114),24,16);
  m.ring(Z*(z0+o.z-.102),X,Y,o.x*.929,.037,goldleaf,24,7);
 }
 m.frustum(Z*(z0+1.04),Z*(z0+1.287),.082,.009,goldleaf,14);
 t.reset();
}
void bridges(Parts&out){
 V p(362.19,291.35);
 Trio t(out,p);
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 walkway(t,{{363.65,289.57},{373.86,279.94},{382.06,289.34},{388.34,286.68},{390.99,293.5},{397.02,294.55},{394.01,302.96}},2.32,.479,true);
 stones(t);
 Transform form(p,43*deg);t.set(form);
 b.block(0,0,.259,7.314,7.36,.237,rock);
 m.rect(Z*.499,X*7.204,Y*7.237,M(92,0xb9afa1));
 for(int s:{-1,1})for(int j:{-1,1})m.block(s*3.008,j*3.106,-1.046,.389,.409,1.392,M(SAND,0xa19983));
 shortRail(t,{-3.54,-3.549,.499},{-3.54,3.549,.499});
 shortRail(t,{-3.54,3.549,.499},{3.567,3.549,.499});
 shortRail(t,{3.567,3.549,.499},{3.567,-1.03,.499});
 shortRail(t,{-3.54,-3.549,.499},{-1.28,-3.549,.499});
 shortRail(t,{1.041,-3.549,.499},{3.51,-3.549,.499});
 t.reset();
 Transform v(V(365.1,291.58),.065);
 t.set(v);m.block(.409,.11,.229,3.474,3.214,.252,M(92,0xcfbda4));
 t.reset();
 // The narrow platform tucked under the bank trees, also seen in the overhead.
 t.set(Transform({340.6,313.9},-.615));
 m.block(0,0,-.033,5.86,4.53,.29,M(WOOD,0x906a4e));
 for(int j=-9;j<10;j++)d.block(j*.307,0,.258,.294,4.46,.024,M(WOOD,j%3?0x99694b:0x81583f));
 t.reset();
 V r(410.91,269.65,.22);
 m.pole(r-Z*.693,.63,2.39,rock,26);
 m.ring(r+Z*.34,X,Y,2.29,.089,pearl,32,7,PI*.5f,PI);
 for(int j=0;j<=8;j++)m.pole(r+polar(PI*.5+PI*j/8,2.29)-Z*.16,.53,.081,pearl);
 // Lattice fencing on the land bridge between the two ponds
 for(int side:{-1,1}){
  V start=V(312.512+side*7.47,281,.003);
  Transform x(start,-.312*deg);
  t.set(x);
  b.block(0,24.5,0,.342,49.01,.373,rock);
  for(int j=0;j<=20;j++){
   V c(0,j*2.45,.342);
   if(j==0||j==20||j%4==0)m.box(c-Z*.071,{.393,.431,.638},pearl);
   m.box(c+Z*.421,{.071,.071,.879},pearl);
   if(j==20)continue;
   for(float z:{.136f,.856f})m.beam(c+Z*z,c+Z*z+Y*2.45,.073,.066,pearl);
   for(int k:{-1,1})for(int u=0;u<3;u++){
    V p=c+Y*(1.225f+k*(.083+u*.381f))+Z*.817;
    V end=p+Y*min(.591f,1.225f-(.083f+u*.381f))*k-Z*(u==2?.412:.681);
    d.beam(p,end,.044,.047,pearl);
   }
  }
 }
 t.reset();
}
int main(){Pack p("pavilion");Parts out(p);
 pavilion(out,{368.76,292.31},false);pavilion(out,{224.48,325.82},true);bridges(out);
}
