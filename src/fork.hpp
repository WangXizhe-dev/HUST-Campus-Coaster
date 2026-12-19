// Blue motor and non-motor lane splitter visible in a campus still and a campus still.
void marker(Mesh&m,V a,V dir){
 V across=unit(cross(dir,Z));
 auto w=M(PAINT,0xededdf),strip=M(PAINT,0xeebc31),blue=M(PAINT,0x165fa7),r=M(PAINT,0xde3221);
 auto box=[&](V c,float x,float y,float z,u32 cl){m.obox(c,across*x,dir*y,Z*z,cl);};
 m.frustum(a+Z*.041,a+Z*.765,.296,.228,strip,16);
 for(int k=0;k<16;k++)for(int j=0;j<3;j++){
  auto pt=[&](int x,int y){float u=tau*x/16,h=(.172+.151*y);return a+Z*h+(.314-h*.094)*(across*cosf(u)+dir*sinf(u));};
  m.quad(pt(k,j),pt(k+1,j),pt(k+1,j+1),pt(k,j+1),(k+j)%2?r:w);
 }
 m.pole(a+Z*.697,2.164,.027,w,9);
 V c=a+Z*2.548-dir*.067;
 box(c,.701,.095,.954,w);
 for(int l:{-1,1}){
  V mid=c+across*l*.166-dir*.054;
  box(mid,.315,.017,.91,blue);
  lettering(m,l>0?"bikeLane":"motorLane",mid+Z*.073-dir*.018,.185,.669,.004,w,across,Z);
  V b=mid-Z*.334-dir*.029;
  m.beam(b-across*(l*.059)+Z*.061,b+across*(l*.067)-Z*.066,.022,.018,w,-dir);
  m.beam(b+across*(l*.068)-Z*.059,b+across*(l*.068)+Z*.016,.022,.018,w,-dir);
  m.beam(b-Z*.061,b+across*(l*.071)-Z*.061,.022,.018,w,-dir);
 }
}
