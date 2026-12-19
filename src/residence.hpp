// Two residential buildings above the north bank.
// Locations per OSM 104126947/104126944. Side-view BV1JF1 26.75, oblique BV1xr4 36–42.
// Repeated light, wrapped, windowed projecting bays, unglazed gables, white band and AC brackets.
void hillResidence(Parts&o){
 const u32 plaster=M(PLASTER,0x9e9086), band=M(PLASTER,0xf6f5f0), lawn=M(TURF,0x67622b);
 const u32 roof=M(SHINGLE,0x747779),edge=M(PAINT,0xe7e5dc),plinth=M(CONCRETE,0x82786a);
 for(int i:{0,1}){
  V p=i?V(1232.127,930.701):V(1225.011,897.72),r=i?V(1290.462,925.074):V(1281.217,890.802);
  V along=unit(r-p),back=along.perp();
  float w=dist(p,r),dep=i?11.53:11.78,n=7,dy=3.022f,h=dy*n+.38;
  V center=(r+p)*.5+back*dep*.5f;Trio t(o,center,651,238);
  auto&b=t.b;auto&m=t.m;auto&d=t.d;
  t.set(Transform(p,along,back,Z));
  b.box({w*.5,dep*.5,h*.5-.02},{w,dep,h+.11},plaster);
  b.box({w*.5,dep*.5,.28},{w+.21f,dep+.22f,.62},plinth);
  for(float x:{-.15f,w+.15f}){
   b.tri({x,-.23,h},{x,dep+.23,h},{x,dep*.5,h+1.11},plaster);
   float z=x<0?-.117:w+.117;
   for(float y:{.08f,dep-.08f})m.box({z,y,h*.5},{.171,.25,h},band);
   // Stair lights are set in a paired vertical strip in the otherwise blank gable.
   float side=x<0?-1:1,xc=x<0?-.035:w+.035;
   for(int floor=0;floor<7;floor++)for(int k:{-1,1}){
    V pos(xc,dep*.5+k*.478,2.1+floor*dy);
    b.box(pos,{.088,.636,1.53},M(GLASSGREY,0x384244));
    for(float j:{-1.f,1.f}){
     m.box(pos+Y*j*.347,{.126,.078,1.6},edge);
     m.box(pos+Z*j*.777,{.126,.722,.071},edge);
    }
    d.box(pos+Z*.332,{.169,.666,.052},edge);
   }
   for(int k=0;k<7;k++)m.box({xc,dep*.5,h+.44-.34*k},{.387,3.99f-.095*k,.173},edge);
   for(int k:{-1,1}){
    b.box({xc,dep*.5+k*1.982,h-.438},{.421,.338,2.763},edge);
    d.pole({xc+side*.101,dep*.5+k*4.818,.124},h-.364,.074,M(METAL,0xb8b8af));
   }
  }
  for(float q:{0.f,dep}){
   float l=q==0?-1:1;
   V a(-.39,q+.36*l,h),top(-.39,dep*.5,h+1.121);
   b.quad(a,a+X*(w+.78),top+X*(w+.78),top,roof);
   b.beam(a,a+X*(w+.78),.21,.23,edge);
   for(float x:{0.f,w+.78f})m.beam(a+X*x,top+X*x,.23,.198,edge);
   for(int k=0;k<5;k++){
    float bay=w/5,x=bay*(k+.5);
    for(int j:{-1,1}){
     float xc=x+j*3.054;
     b.box({xc,q+.435*l,h*.5},{3.54,1.46,h},plaster);
     b.box({xc,q+.61*l,h+.03},{3.78,1.34,.236},edge);
     for(float t:{-1.f,1.f})m.box({xc+t*1.724f,q+1.171*l,h*.5},{.097,.127,h},band);
     m.box({x+j*.384,q+.082*l,h*.5},{.138,.14,h},band);
     m.box({x+j*5.179f,q+.079*l,h*.5},{.115,.141,h},band);
     for(int f=0;f<n;f++){
      float z=.44+dy*f;
      m.box({xc,q+1.177*l,z+.333},{3.579,.198,.085},band);
      for(int ix:{-1,1}){
       V pt(xc+ix*1.379,q+1.204*l,z+1.678);
       d.box(pt,{.086,.09,1.78},edge);
      }
      int idx=(f*83+(k+2)*107+(j+1)*19+i*77)%13;
      u32 glass=M(GLASSGREY,idx==0?0x79716b:idx<4?0x41494c:idx<8?0x5c6363:0x514d45);
      u32 shade=M(GLASSGREY,idx<7?0x5b584f:0x6c6b67);
      V a(xc,q+1.19*l,z+1.701);
      b.box(a,{3.329,.083,1.71},glass);
      for(int side:{-1,1}){
       b.box({xc+side*1.783,q+.619*l,z+1.701},{.054,1.107,1.71},shade);
       d.box({xc+side*1.814,q+.619*l,z+1.701},{.055,.058,1.711},edge);
      }
      for(float v:{-.882f,.887f})m.box({xc,q+.64*l,z+1.701+v},{3.676,1.326,.154},band);
      for(int g=-2;g<=2;g++)m.box(a+Y*(.069*l)+X*(.824*g),{.077,.073,1.828},edge);
      d.box(a+Y*(.077*l)+Z*.482,{3.38,.055,.051},edge);
      V s(xc+j*2.394,q+.026*l,z+1.702);
      b.box(s,{1.016,.068,1.558},shade);
      for(int tr:{-1,1}){
       m.box(s+Z*(.806*tr),{1.113,.197,.094},band);
       m.box(s+X*(.529*tr),{.071,.192,1.621},band);
      }
      d.box(s+Y*(.081*l),{.063,.051,1.534},edge);
      if(idx>2){
       V ac(xc-j*2.204,q+.266*l,z+.826);
       m.box(ac,{.814,.461,.533},M(PANEL,idx<6?0xccc3ad:0xe1ddcc));
       d.box(ac-Z*.289,{.93,.686,.064},frg);
       d.tube(ac+Y*(.232*l),ac+Y*(.244*l),.189,M(METAL,0x7a7a6f),12);
      }
     }
    }
    m.box({x,q+.04*l,h*.5},{.64,.19,h},band);
   }
  }
  if(!i){
   for(int k=0;k<54;k++){
    V c(k*1.044,-1.64-.256*(k%3),.448);
    m.orb(c,{.944,1.11,.819+.148*(k%4)},M(TURF,(k%4)?0x716c2e:0x71652a),9,6);
   }
  }
  t.reset();
 }
}
