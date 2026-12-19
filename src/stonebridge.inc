// Flat cast relief panels separated by square stone posts. Central stair
// and smooth ramps to either side. See field guide locations 20 and 21.
void stoneRail(Mesh&m,Mesh&d,V a,V b,bool alternate){
 u32 chalk=M(PLASTER,0xf1f0e8),floral=M(PAINT,0xd3d2c9);
 V u=unit(b-a),v=unit(u.xy()).perp();
 m.beam(a+Z*.086,b+Z*.086,.292,.185,chalk);
 m.beam(a+Z*.925,b+Z*.925,.198,.119,chalk);
 m.beam(a+Z*.718,b+Z*.718,.168,.074,chalk);
 m.box(a+Z*.612,{.161,.192,1.18},chalk);
 m.beam(a+Z*.422,b+Z*.422,.116,.539,rail);
 d.box(a+Z*1.19,{.172,.211,.081},chalk);
 for(int side:{-1,1}){
  V off=v*(.064*side);
  for(int i=0;i<2;i++){
   V q=mixv(a,b,.25f+.5f*i)+off+Z*.427;
   d.obox(q,u*.497,v*.016,Z*.43,floral);
   for(int t:{-1,1}){
    d.obox(q+Z*(t*.209f),u*.49,v*.021,Z*.027,chalk);
    d.obox(q+u*(t*.236f),u*.027,v*.021,Z*.421,chalk);
   }
   for(int k=0;k<6;k++){
    float s=k*PI/3.f+(alternate?.132f:.441f);
    V radial=u*cosf(s)+Z*sinf(s),wing=u*sinf(s)-Z*cosf(s);
    V center=q+off*.176;
    d.tri(center,center+radial*.113+wing*.032,center+radial*.186,rail);
    d.tri(center,center+radial*.186,center+radial*.113-wing*.032,rail);
   }
  }
 }
}
