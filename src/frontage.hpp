// Yuyuan Road. These are a surface reconstruction, not measured drawings.
// North: OSM 104126945, 950, 954, 970, 971, BV1Li4 (1275..1323s),
// BV1LL4 (247..273s), and 6aa67cec (current lane dividers and balcony bays).
// Unconfirmed business names deliberately omitted. Coordinates are in the rotated campus frame.
namespace Yu {
const u32 renderwhite=M(PLASTER,0xe7e5dc),shadegrey=M(PANEL,0xa2988f),linen=M(PAINT,0xf1ede4);
const u32 iron=M(METAL,0x30343a),stone=M(SLAB,0xb4ab9c),steel=M(METAL,0x7c8788),pave=M(PAVE,0xbcb2a0);
const u32 bevel=M(CONCRETE,0xd7cbb3),gray=M(PANEL,0x978e84),tint=M(GLASSGREY,0x5e787c);
u32 shadeglass(int n){return M(GLASSGREY,(n%7==0)?0x879390:(n%6==1)?0x909ca3:(n%4==2)?0x5b6870:(n%3==1)?0x657783:0x4d5c61);}
void apartments(Parts&o,V a,V z,int units,int floors,float depth,bool raised){
 V X0=unit(z-a),Y0=X0.perp();
 float w=dist(a,z),dx=w/units,h0=raised?5.18f:4.94f,h=h0+(floors-1)*3.055f;
 V mid=(a+z)*.5;
 auto&b=o.at(mid,3700,0,0,100);auto&m=o.at(mid,565);auto&d=o.at(mid,162);
 auto box=[&](Mesh&t,V p,float x,float y,float z,u32 c){t.obox(p,X0*x,Y0*y,Z*z,c);};
 u32 base=M(PLASTER,0xb4aaa1),frame=M(METAL,0xcacac7),dark=M(PAINT,0x383432);
 const u32 band[]={0x413736,0x392d28,0x7e2e23,0xc4ad7b,0x303036,0x274153,0x822620,0x243961,0x4e4740};
 box(b,mid+Y0*depth*.5+Z*h*.5,w,depth,h,renderwhite);
 box(b,mid+Y0*depth*.5+Z*h,w+.64,depth+.64,.31,bevel);
 // Tower ends have one narrow light in the stairwell.
 for(int side:{-1,1}){
  V end=mid+X0*(side*(w*.5+.026f));
  for(int k=1;k<floors;k++){
   V p=end+Y0*depth*.47f+Z*(h0+(k-.67f)*3.055);
   m.rect(p,Y0*(.746*side),Z*1.259f,shadeglass(k));
   box(m,p-Z*.684f,.15,.972,.096,bevel);
  }
  box(m,end+Y0*depth*.79f+Z*h*.5,.113,.137,h,shadegrey);
 }
 b.quad(a+Y0*depth+Z*.29,z+Y0*depth+Z*.29,z+Y0*depth+Z*h,a+Y0*depth+Z*h,M(WIN,0xd6d0c3),units*7,floors,0,100,Y0);
 for(int g=0;g<units;g++){
  V c=a+X0*((g+.5)*dx);
  // Recessed balcony bays and an outer, set-back centre bay.
  if(!raised){
   V l=c-X0*(.5f*dx+.22f),r=c+X0*(.5f*dx+.22f),v=Y0*(depth+.61);
   float rise=1.58;
   for(int side:{-1,1}){
    V rim=(side<0?l:r)-Y0*.33+Z*(h+.216);
    V ridge=c-Y0*.33+Z*(h+rise);
    b.quad(rim,ridge,ridge+v,rim+v,M(ROOF,0x655f56));
    b.tri(rim,ridge,c-Y0*.33+Z*h,renderwhite);
    b.beam(rim,ridge,.31,.226,bevel);
   }
  }
  box(b,c+Z*h0*.5-Y0*.28,dx,.62,h0,base);
  box(m,c-Y0*1.535+Z*.49,dx,3.084,.977,stone);
  box(m,c-Y0*1.565+Z*.992,dx,3.12,.087,bevel);
  for(int k=0;k<6;k++)box(m,c-Y0*(4.673-.28*k)+Z*(.221f+.073f*k),dx,.284,.16+.146*k,stone);
  for(int side:{-1,1}){
   V r=c+X0*(side*dx*.48)-Y0*.708;
   box(m,r+Z*(.5*h),.23,.24,h,bevel);
   box(m,r-X0*side*.142-Y0*.17+Z*(.492*h),.094,.122,.972*h,M(METAL,0xaaa9a0));
   for(int i=1;i<floors-1;i++){
    V p=r-X0*side*1.012-Y0*1.02+Z*(h0+i*3.055-2.245);
    box(d,p,.884,.421,.617,M(METAL,0xdedbd3));
    for(int v=-1;v<=1;v++)box(d,p-Y0*.216+Z*v*.106,.74,.025,.048,frg);
   }
  }
  box(b,c-Y0*.676+Z*4.716,dx,1.67,.261,bevel);
  // Narrow glazed shops, sash strips, some roller shutters, no imaginary lettering.
  for(int j=0;j<4;j++){
   int pkey=(g+1)*7+j+int(a.x);
   V q=c+X0*((j-1.5)*dx*.25)-Y0*.665;
   float l=dx*.25-.127;
   box(m,q+Z*4.024,l,.316,.94,M(PAINT,band[pkey%9]));
   bool closed=pkey%6==3;
   box(m,q+Z*2.312,l,.138,2.656,closed?M(METAL,0x898580):M(GLASSGREY,pkey%5?0x273b40:0x8c775e));
   for(int k=-2;k<=2;k++)box(d,q+X0*(l*.25*k)-Y0*.094+Z*2.347,.053,.08,2.65,steel);
   box(d,q-Y0*.123+Z*3.23,l,.089,.059,steel);
   if(closed)for(int k=0;k<15;k++)box(d,q-Y0*.169+Z*(1.187+k*.145),l,.082,.024,M(METAL,0x6c6967));
   if(!closed){
    V top=q+Z*3.459-Y0*.465;
    box(m,top,l,1.121,.136,bevel);
    box(m,top-Y0*.558-Z*.052,l,.058,.181,M(PAINT,band[pkey%9]));
    for(int s:{-1,1})box(d,q+X0*(s*l*.478)-Y0*.24+Z*2.388,.226,.32,2.84,base);
   }
   if(pkey%4==1){
    box(m,q-Y0*2.29+Z*1.323,l*.54,.816,.62,bevel);
    m.orb(q-Y0*2.29+Z*1.69,{l*.312,.534,.47},M(TURF,0x445021),10,6);
   }
  }
  for(int l=0;l<8;l++){
   V p=c+X0*dx*((l-3.5)/8);
   bool outside=l==0||l==7,balcony=l==1||l==6,deep=l==2||l==5;
   float width=dx*.125f-(deep?.45f:outside?.721f:.249f);
   float off=outside?.946f:balcony?1.362f:deep?.127f:.568f;
   if(l==1||l==6||l==3)box(b,p+Z*(h0+h)*.5f-Y0*.054,dx*.136,.143,h-h0,shadegrey);
   for(int k=1;k<floors;k++){
    int key=k*6+l*17+int(p.x);
    float floor=h0+(k-1)*3.055f;
    V foot=p+Z*floor;
    V q=foot-Y0*off;
    u32 glass=shadeglass(key);
    if(!deep){
     box(b,foot+Z*.136-Y0*(off*.5f),width+.258,off+.26,.237,linen);
     if(outside||!balcony||key%4!=1){
      float ht=outside?2.459:balcony?2.348:1.908;
      V top=q+Z*(2.789f-.5f*ht);
      box(m,top+Y0*(off*.5),width,off+.059,ht,glass);
      box(m,q+Z*(2.789f-ht)*.5+Y0*(off*.5f),width+.084,off+.042,2.79f-ht,balcony?shadegrey:renderwhite);
      for(int j=-2;j<=2;j++)box(d,top+X0*(j*.248*width)-Y0*.062,.064,.075,ht,j==2||j==-2?frame:steel);
      box(m,q-Y0*.069+Z*2.29,width,.085,.052,steel);
      for(int s:{-1,1})box(d,q+X0*(s*.5*width)+Y0*off*.502+Z*2.29,.09,off,.053,steel);
      if(key%7==2||key%11==3){
       for(int j=0;j<16;j++)box(d,top+X0*((j-7.5f)*.062f*width)-Y0*.13,.019,.027,ht,frame);
       for(int j:{-1,1})box(d,top-Y0*.127+Z*(j*.512),width,.032,.024,frame);
      }
     }else{
      box(m,foot+Z*1.351-Y0*.046,width,.09,2.57,glass);
      for(int j=0;j<5;j++)box(m,q+Z*(.37+.227*j),width,.062,.041,iron);
      for(int s:{-1,1})box(d,q+X0*(s*width*.483)+Z*.725,.050,.088,1.148,iron);
     }
    }else{
     m.rect(q+Z*1.838,X0*width*.694,Z*1.564,glass);
     box(m,q+Z*1.019,width*.82,.224,.085,bevel);
     if(key%3!=1){
      box(d,q+Z*.52-Y0*.27,.803,.461,.537,linen);
      d.tube(q+Z*.53-Y0*.49,q+Z*.53-Y0*.52,.183,steel,10);
     }
    }
   }
   if(!deep)box(b,p+Z*h-Y0*off*.5,width+.374,off+.63,.23,linen);
  }
 }
}

// Hongjing's low north-facing road frontage, matched with both directions
// 1296-1319 and 226-258. Fenestration between camera positions is estimated.
void arch(Mesh&m,V c,float w,float h,bool roundTop,u32 glass){
 float r=w*.5;
 V base=c-Z*(roundTop?r*.46:0);
 m.rect(base,-X*w,Z*h,glass);
 m.box(base-Y*.004f-Z*(.5f*h),{w+.24,.169,.109},linen);
 for(float s:{-1.f,1.f})m.box(base+X*(s*r),{.112,.142,h+.038},bevel);
 m.box(base+Y*.038,{.063,.061,h},iron);
 for(float s:{-.23f,.23f})m.box(base+Z*s*h+Y*.039,{w,.053,.032},iron);
 V cap=base+Z*(h*.5f);
 m.box(cap,{w+.18,.114,.082},bevel);
 if(roundTop){
  auto pt=[&](int i){float a=i*PI/14;return cap+(X*cosf(a)+Z*sinf(a))*r;};
  for(int j=0;j<14;j++){
   m.tri(cap,pt(j+1),pt(j),glass);
   m.beam(pt(j),pt(j+1),.15,.124,bevel,Y);
   if(j%4==3)m.beam(cap+Y*.02,pt(j)+Y*.02,.038,.038,iron,Y);
  }
 }
}
void small(Parts&o,float start,float end,float y,float h,int mode,u32 tone,bool shutters,bool shops){
 auto center=V((start+end)*.5,y),q=center;
 float width=end-start,depth=10.04f;
 auto&b=o.at(q,1820);auto&m=o.at(q,364);auto&d=o.at(q,144);
 auto col=M(PLASTER,tone);
 auto roof=M(ROOF,mode==1?0x443d37:0x69625c);
 auto trim=M(PAINT,mode==2?0xe7decf:0xe9ceb3);
 auto sill=M(PANEL,0xa88470);
 b.box(q-Y*depth*.5+Z*h*.5,{width,depth,h},col);
 b.box(q-Y*depth*.5+Z*h,{width+.29,depth+.49,.253},sill);
 if(mode==1){// pitched tiled roof
  for(int s:{1,-1}){
   V l=q-X*(.5*width+.257)+Y*.218+Z*(h+.09),r=l+X*(width+.514);
   V u=-Y*(.5*depth+.311);
   V t=l+u+Z*1.846;
   if(s==1){
    b.quad(l,t,t+X*(width+.514),r,roof);
    b.beam(l,r,.189,.22,trim);
   }else{
    b.quad(l+u*2,r+u*2,t+X*(width+.514),t,roof);
    for(float x:{0.f,width+.514f}){
     b.tri(l+X*x,l+X*x+u*2,t+X*x,col);
     b.beam(l+X*x,t+X*x,.137,.173,linen);
     b.beam(t+X*x,l+X*x+u*2,.137,.173,linen);
    }
   }
  }
 }else{
  m.box(q+Z*(h+.227),{width+.483,.788,.311},bevel);
  m.box(q+Z*(h-.16),{width+.122,.319,.221},trim);
  if(mode==2){
   for(float i=4.04;i<h-.19;i+=.305)m.box(q+Z*i,{width,.103,.113},M(PLASTER,shade(tone,.811)));
   for(float i=4.04;i<h-.19;i+=.305)d.box(q-X*.5*width-Y*depth*.5+Z*i,{.093,depth,.094},M(PLASTER,shade(tone,.879)));
  }else for(int j=0;j<3;j++){
   float w=width*.32;
   V p=q+X*((j-1)*w)+Z*(h+.63);
   m.box(p,{w,.065,.061},linen);
   for(int j=0;j<18;j++)m.box(p+X*(w*.055*(j-8.51))-Z*.211,{.022,.052,.481},linen);
  }
 }
 int N=max(2,(int)(width/3.74));
 for(float t:{-.5f,.5f}){
  V edge=q+X*(t*width);
  m.box(edge+Z*.5*h,{.238,.266,h},trim);
  m.box(edge+Y*.184+Z*.5*h,{.079,.069,h},sill);
 }
 for(int j=0;j<N;j++){
  V p=q+X*((j-(N-1)*.5)*width/N)+Y*.077;
  if(mode||h>6.4){
   arch(m,p+Z*5.533,mode==2?1.5f:1.779f,mode==2?1.78f:1.72f,mode==2,shadeglass(j+2));
   if(shutters){
    for(int k=-7;k<=7;k++)d.box(p+X*(k*.118)+Y*.092+Z*5.563,{.025,.055,1.721},linen);
    for(int k:{-1,1})m.box(p+Y*.103+Z*(5.562+k*.57),{1.799,.064,.034},linen);
   }
   if(h>9.46)arch(m,p+Z*8.484,1.4,1.2,true,tint);
  }
  if(!shops){
   if(j==1){
    m.box(p+Z*1.425,{1.56,.103,2.583},shadegrey);
    m.box(p+Z*2.886,{2.424,.703,.207},bevel);
    for(int t:{-1,1})m.beam(p+X*(1.25*t)+Z*2.979,p+Z*3.612,.267,.185,trim,Y);
   }else arch(m,p+Z*1.827,1.46,1.596,false,tint);
   continue;
  }
  float w=width/N;
  V front=p+Y*.042;
  m.box(front+Z*1.678,{w-.152,.174,3.094},M(GLASSGREY,j%2?0x3d4b4f:0x253137));
  for(int k=-2;k<=2;k++)m.box(front+Y*.122+X*(w*.246*k)+Z*1.682,{.074,.083,3.11},k%2?steel:iron);
  m.box(front+Y*.092+Z*2.654,{w,.155,.089},steel);
  if(mode!=2)m.box(front+Y*.174+Z*2.877,{w,.51,.072},trim);
  auto c=mode==2?0x453b37:mode==1?0x9e4f36:0x26394b;
  if(start<=866.f)c=0x82352c;
  m.box(p+Z*3.685,{w-.025,.342,1.034},M(PAINT,c));
  m.box(p+Z*4.203,{w,.422,.082},bevel);
  for(float t:{-.154f,.154f})d.box(front+X*t+Y*.167+Z*1.52,{.039,.096,.672},steel);
 }
}
void run(Parts&o){
 apartments(o,{694.59,903.11},{767.88,902.6},2,17,23.28,true);
 apartments(o,{783.42,899.75},{833.59,899.89},2,10,12.69,false);
 apartments(o,{844.4,899.74},{898,900.27},2,10,11.79,false);
 apartments(o,{911.14,900.76},{965.22,901.4},2,10,14.28,false);
 apartments(o,{1009.37,901.17},{1086.30,899.5},3,10,15.08,false);
 // Low row prior to the office. Bays grouped by visible roof changes, not tenants.
 small(o,843.04,858.86,873.16,7.44,1,0xd0bda9,false,true);
 small(o,866.34,887.38,873.64,8.51,1,0xd9c6ad,true,false);
 small(o,910.87,922.93,873.91,7.39,1,0xdccfba,true,false);
 small(o,924.3,936.45,874.35,7.51,0,0xa35d43,true,false);
 small(o,936.46,951.81,873.79,9.94,2,0xc9916c,false,true);
 small(o,951.82,960.74,873.67,7.52,1,0xad6c50,true,false);
 small(o,960.75,971.14,873.85,8.05,0,0xbd805f,false,true);
 small(o,971.15,977.9,874.01,9.87,0,0xb76f50,true,false);
 small(o,977.91,991.1,874.07,7.81,1,0xae6847,true,false);
 small(o,991.11,1006.09,874.43,9.96,2,0xd2986e,false,true);
 small(o,1006.10,1018.31,874.29,7.95,1,0xb27050,true,false);
 SlopeEntry::texture(o);
 // The iron fence on the south side before the shop row.
 for(float i=682.12;i<797.f;i+=2.51){
  if(i>740&&i<754)continue;
  V a(i,874.98f-(i-682)*.014f,.08),z=a+X*2.51-Y*.035;
  auto&m=o.at(a,265);
  m.pole(a,2.03,.068,iron,6);
  for(float h:{.21f,1.83f})m.beam(a+Z*h,z+Z*h,.074,.079,iron);
  for(int k=0;k<14;k++)m.box(mixv(a,z,k/14.f)+Z*.983,{.035,.036,1.92},iron);
 }
}
}
