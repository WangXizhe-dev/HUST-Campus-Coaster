#pragma once
// Center ground. Seat blocks and the eight tensile fabric bays traced from the PE office aerial.
void stand(Parts&out){
 Trio t(out,{509,220},698,242);auto&b=t.b;auto&m=t.m;auto&d=t.d;
 t.set(Transform(V(509.37,220)));
 u32 cool=M(PAINT,0x296389),cream=M(PAINT,0xe5e4d7),iron=M(STEEL,0xb6b9b7),paint=M(PAINT,0xb33832),back=M(CONCRETE,0x9d9787);
 for(int j=0;j<12;j++){
  float x=4.955-j*.956,z=.323+j*.389;
  b.block(x,0,.06,.965,117.58,z,back);
  m.rect({x,0,z+.071},X*.959,Y*117.57,pearl);
  if(j==0||j>10)continue;
  // From the pitch, reading south to north H U and S T.
  auto isred=[](int code,int u,int y){
   if(u<0||u>7||y<0||y>7)return false;
   int x=code==1?7-u:u;
   if(code==0)return x<2||x>=6||(y>=3&&y<=4);
   if(code==1)return ((x<2||x>=6)&&y>0)||(y<2&&x>0&&x<7);
   if(code==2)return y==7||y==0||y==3||y==4||(y>4&&x<2)||(y<3&&x>=6);
   return y>=6||x==3||x==4;
  };
  for(int s:{1,-1})for(int i=1;i<=95;i++){
   float y=(i-.5)*.599;
   if(std::abs(y-14.48)<1.17||std::abs(y-36.1)<1.014||std::abs(y-56.35)<.99)continue;
   if(y<13.36&&j<=4)continue;
   int col=int((y-15.56)/.60);if(s<0)col=31-col;
   int index=(s<0?0:2)+(col>=16);int glyphcol=int(floorf((col%16-1)/1.73));
   bool red=y>15.56&&y<34.76&&isred(index,glyphcol,j-2);
   u32 c=red?paint:y>36.9?(rn()<.44f?cool:cream):rn()<.116f?cream:cool;
   V p(x,y*s,z+.275);
   m.box(p,{.452,.514,.116},c);
   d.obox(p-X*.225+Z*.168,V(.063,0,.011),Y*.507,V(-.066,0,.384),c);
   d.box(p-Z*.152,{.293,.313,.194},frg);
   d.box(p+Z*.061,{.418,.456,.012},shade(c,.82));
  }
 }
 for(int s:{-1,1}){
  for(float y:{14.47f,36.11f,56.31f}){
   V a(5.43,y*s,.38),e(-5.84,y*s,4.987);
   handrail(m,a,e,1.016,1.89,iron,2);
  }
  m.block(-5.631,47.16*s,4.49,.534,23.21,.657,rock);
 }
 // Elevated central viewing platform with light front panels.
 b.block(2.69,0,.087,5.376,26.83,1.871,pearl);
 b.block(2.77,0,1.945,5.6,26.932,.126,paint);
 m.block(5.34,0,.432,.16,26.21,1.031,M(PAINT,0xcacdd0));
 for(int i=-12;i<=12;i++)m.block(5.44,i*1.059,.282,.097,.083,1.311,frg);
 handrail(m,{5.411,-13.21,2.095},{5.411,13.21,2.095},.733,2.078,iron,3);
 // Wing walls, stair aisles and shadow gaps along the rear.
 for(int i=-10;i<=10;i++)m.block(-5.931,i*5.648,.119,.45,.57,4.786,pearl);
 for(int s:{1,-1})m.block(-6.081,s*29.31,.257,.12,58.4,.372,rock);
 // Continuous fabric membrane. A narrow, curved waist below each suspension mast.
 for(int j=0;j<8;j++){
  float y=(j-3.5)*9.106;
  V col(-5.653,y,.168),head(-3.147,y,13.776);
  b.pole(col,12.282,.141,pearl,10);
  b.tube(col+Z*5.311,head,.154,frw,9);
  m.tube(head,head+Z*.727,.065,iron,7);
  m.tube(head+Z*.699,col+Z*11.83,.038,frg,6);
  auto canopy=[=](float u,float v){
   float xd=u<0?u*3.823:u*9.561;
   float x=head.x+xd;
   float l=sqrtf(u*u+v*v);
   float weight=powf(sat(1.f-l*.87f),2.64f);
   float z=9.92+.22f*u-1.29f*v*v-.47f*u*u+1.425f*weight+1.15f*sqrtf(max(0.f,1-v*v));
   return V(x,y+v*4.553,z);
  };
  int nx=12,ny=8;
  for(int k=-nx;k<nx;k++)for(int l=-ny;l<ny;l++){
   V a=canopy(float(k)/nx,float(l)/ny),r=canopy(float(k+1)/nx,float(l)/ny);
   V q=canopy(float(k)/nx,float(l+1)/ny),s=canopy(float(k+1)/nx,float(l+1)/ny);
   b.quad(a,r,s,q,M(CLOTH,0xf5f3ed));
   if(l==-ny||l==ny-1)m.tube(l==-ny?a:q,l==-ny?r:s,.044,iron,5);
   if(k==nx-1||k==-nx)m.tube(k==-nx?a:r,k==-nx?q:s,.073,iron,5);
   if(l==0||l==-4||l==4)d.tube(a,r,.013,M(CLOTH,0xd4d3d1),4);
  }
  for(int sign:{-1,1}){
   V a=canopy(1,sign),c=canopy(-1,sign);
   m.beam(a-Z*.16,c-Z*.16,.138,.212,iron);
   m.tube(a,head+Z*.689,.028,frg,5);
   m.tube(col+Z*6.54,c,.1,iron,6);
   m.tube(head+Z*.685,c,.023,frg,5);
   if(sign==1&&j<7)m.tube(head+Z*.57,head+Z*.57+Y*9.106,.037,pearl,5);
  }
 }
 handrail(m,{-5.82,-58.7,5},{-5.82,58.7,5},1.19,2.51,frg,4);
 t.reset();
}
