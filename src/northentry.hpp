// A block, north face along the rising road. Elevation reconstructed from
// a campus still and the wide view from the forecourt. Local X increases west.
// No air conditioners on this face. Dimensions of the reveal and lobby inferred.
namespace AEntrance {
constexpr float cx=-2.674f, cw=24.72f, ch=14.415f, depth=4.64f;
const u32 limestone=M(PLASTER,0xf9faf6),bone=M(PAINT,0xf6f7f6),inset=M(PLASTER,0xc0cdd4);
const u32 bluegrey=M(GLASSGREY,0x344a52),shadow=M(CONCRETE,0x585854);
void shell(Trio&t,float x,float y,float w,float l) {
  Mesh& b=t.b;
  b.block(x-.5*depth,y,-.13,w-depth,l,roofZ+.13,wall);
  b.block(x-.5*depth,y,0,w-depth+.32,l+.49,floorZ,plinth);
  float a=-l*.5,b1=cx-cw*.5,c=cx+cw*.5,e=l*.5;
  for(auto pair:{array<float,2>{a,b1},array<float,2>{c,e}}){
    float mid=(pair[0]+pair[1])*.5,len=pair[1]-pair[0];
    b.block(x+w*.5-depth*.5,y+mid,-.139,depth+.011,len,roofZ+.139,limestone);
    b.block(x+w*.5-depth*.5,y+mid,-.07,depth+.172,len,.65,plinth);
  }
  b.block(x+w*.5-depth*.5,y+cx,ch,depth,cw,roofZ-ch,limestone);
}
void skylights(Trio&t,float x,float y,float w,float l){
 Mesh&b=t.b;Mesh&m=t.m;Mesh&d=t.d;
 for(int side:{1,-1}){
  for(int q=-1;q<=1;q+=2){
   for(int j=0;j<6;j++){
    V o(x+side*(w*.5-2.718),y+q*(20.7+6.51*j),roofZ+.32);
    V u=Y*2.272,v=X*2.679*side;
    V p=o-v+Z*3.334;
    b.quad(o+v-u,o+v+u,p+u,p-u,M(GLASSGREY,0x66838a));
    b.quad(o-v-u,p-u,p+u,o-v+u,ice2);
    for(int i:{-1,1}){
     b.tri(o-v+u*i,o+v+u*i,p+u*i,limestone);
     m.beam(o+v+u*i,p+u*i,.185,.193,bone);
    }
    for(int k=-1;k<=1;k++)d.beam(o+v+u*(.5*k)+Z*.033,p+u*(.5*k)+Z*.033,.06,.073,frame);
    for(int k=0;k<5;k++){
     V r=mixv(o+v,p,k/4.f)+Z*.042;
     m.beam(r-u,r+u,.084,.081,frame);
    }
   }
  }
 }
 for(int i=0;i<5;i++)m.block(x+i*1.586-3.2,y+2.41,roofZ+.339,.914,1.34,1.402,ice);
 for(int i=-2;i<=2;i++)m.pole({x+i*2.29,y+l*.5-3.68,roofZ+4.22},2.45,.23,ice2,9);
}
void north(Trio&t,float len){
 Mesh&b=t.b;Mesh&m=t.m;Mesh&d=t.d;
 const float right=cx+cw*.5,left=cx-cw*.5;
 // The masonry grid projects clear of the recessed glazing.
 b.block(0,-.121,23.873,len,.254,roofZ-23.873,bone);
 b.block(0,-.24,23.743,len,.18,.171,limestone);
 b.block(0,-.112,18.607,len,.307,1.253,limestone);
 b.block(0,-.139,14.428,len,.306,1.204,limestone);
 for(int side:{-1,1}){
  float lo=side<0?(-len*.5+4.73):right;
  float hi=side<0?left:(len*.5-1.298);
  for(int k=0;k<3;k++){
   float z=k==0?.19:k==1?5.576:10.15;
   b.block((lo+hi)*.5,-.11,z,hi-lo,.296,k==0?.994:1.135,inset);
  }
  int n=side<0?7:8;
  float dx=(hi-lo)/n;
  for(int j=0;j<n;j++){
   float xx=lo+dx*(j+.5);
   for(int k=0;k<2;k++){
    float h=k==0?3.85:3.32,z=k==0?3.42:8.46;
    pane(t,{xx,-.04,z},dx-1.208,h,6,2,frame,0,.056,1);
    m.block(xx,-.245,z-.5*h-.118,dx-1.016,.492,.148,ice2);
   }
   for(int j1=0;j1<=1;j1++)m.block(xx+(j1-.5)*dx,-.238,.252,.686,.45,10.897,limestone);
  }
 }
 // Two tall stories of paired lights and the large transom above the entrance.
 int N=22;float l=-len*.5+4.83,r=len*.5-1.29,dx=(r-l)/N;
 for(int j=0;j<N;j++){
  float xx=l+(j+.5)*dx;
  for(int k:{-1,1}){
   float center=xx+dx*.219*k,w=dx*.335;
   bool port=center+w*.5>left&&center-w*.5<right;
   if(!port){
    pane(t,{center,-.032,12.94},w,3.24,2,2,frame,0,.048,1);
    m.block(center,-.189,14.531,w+.22,.346,.994,M(PANEL,0x8a989c));
   }
   pane(t,{center,-.031,17.042},w,3.24,2,2,frame,0,.049,1);
   pane(t,{center,-.031,21.852},w,2.759,2,2,frame,0,.049,1);
   d.block(center,-.205,20.374,w+.12,.395,.12,frame);
   if(!port)d.block(center,-.218,11.25,w+.146,.397,.142,frg);
  }
  for(float q:{-.5f,0.f}){
   float a=xx+dx*q;
   bool core=a>left&&a<right;
   float s=core?ch:10.721;
   m.block(a,-.266,s,q==0?.519:1.026,.46,23.796-s,limestone);
  }
 }
 // The narrow glazed vertical return beside the A stair.
 V end(-len*.5+2.113,-.123,0);
 b.block(end.x,-.07,.082,4.16,.162,roofZ+1.536,wall);
 for(int j=0;j<5;j++)pane(t,end+Z*(3.199+j*4.584),1.867,3.947,2,3,frb,1);
 b.block(end.x,-.134,roofZ-.035,4.26,.271,1.645,wall);
 b.block(end.x+2.55,-.146,24.339,5.34,.267,3.132,bluegrey);
 // Cut-through covered entrance. Two pairs of circular columns and a deep square canopy.
 b.block(cx,depth-.063,1.379,cw,.14,ch-1.379,M(GLASSGREY,0x182a31));
 b.block(cx,depth*.5,ch-.146,cw,depth,.164,ice);
 for(int s:{-1,1}){
  b.block(cx+cw*.501*s,-.157,.376,1.025,.39,ch,limestone);
  m.block(cx+(cw*.5-.043)*s,depth*.5,1.293,.144,depth,ch-1.341,ice);
 }
 for(int j=-8;j<=8;j++){
  m.block(cx+j*cw/16.f,depth-.158,1.301,.115,.158,ch-1.438,frg);
  if(j!=8)m.block(cx+(j+.5)*cw/16,depth-.141,1.358,cw/16-.111,.112,3.211,shade(bluegrey,.92+.017*j));
 }
 for(int j=0;j<5;j++)m.block(cx,depth-.196,1.38+j*2.94,cw,.18,.148,frg);
 #include "portico.inc"
}
}
