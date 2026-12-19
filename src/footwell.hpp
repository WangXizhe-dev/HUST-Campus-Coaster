 // Saddle-stitched cockpit liner. Shallow ribs sit between the padded dash
 // and the floor of the carriage. The onboard view grazes it on hard banks.
 {
  u32 port=M(LEATHER,0x4b302d),dark=M(LEATHER,0x312724),edge=M(LEATHER,0x6d3e36);
  u32 cord=M(CLOTH,0xae7757),border=M(LEATHER,0x63342e);
  auto place=[&](float x,float t,float thick=0.f){
   V a=contour(x)-Z*.309f,b=V(.552f*x,.12f,.037f);
   V p=mixv(a,b,t);
   return p+Z*(.0068f+thick+.016f*sinf(PI*t));
  };
  const int ribs=11;
  for(int k=0;k<ribs;k++){
   float l=-1+2.f*k/ribs,r=-1+2.f*(k+1)/ribs;
   for(int j=0;j<12;j++){
    const float t=j/12.f,v=(j+1)/12.f;
    for(int h=0;h<10;h++){
     float x=mixf(l,r,h/10.f),y=mixf(l,r,(h+1)/10.f);
     float u=.0132f*powf(max(.0001f,sinf(PI*h/10)),.459f);
     float b=.0132f*powf(max(.0001f,sinf(PI*(h+1)/10)),.459f);
     m.quad(place(x,t,u),place(x,v,u),place(y,v,b),place(y,t,b),h==0||h==9?dark:(k>1&&k<9?port:border));
    }
    if(k&&k<ribs){
     m.tube(place(l,t,.0061),place(l,v,.0061),.0033,edge,7,0);
    }
   }
   if(k&&k<ribs)for(int j=0;j<50;j++){
    float t=j*.018f+.041f;
    m.tube(place(l,t,.0098),place(l,t+.00915,.0098),.00096,cord,5,0);
   }
  }
  for(int b=0;b<2;b++){
   float t=.045f+b*.008f;
   for(int j=0;j<84;j++){
    float x=-1+2*j/84.f,y=-1+2*(j+1)/84.f;
    m.tube(place(x,t,.0151),place(y,t,.0151),b?.0029f:.0045f,b?welt:edge,7,0);
   }
  }
  for(int side:{-1,1}){
   for(int j=0;j<6;j++){
    float t=.104f+.118*j;
    V p=place(side*.914,t,.0146f);
    m.pole(p,.004,.0083,spine,12);
    m.pole(p+Z*.0039,.0037,.0057,perla,6);
   }
  }
 }
