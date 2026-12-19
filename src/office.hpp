// The orange office block on the south retaining wall. Window bands and dark fence from BV1LL4y1i7n7 (3:37-3:50).
void orangeOffice(Parts&out){
 V center(1051.3,868.24,0);
 auto&b=out.at(center,4200);auto&m=out.at(center,450);auto&d=out.at(center,158);
 const float w=60.4f,l=13.94f,z=20.66f;
 u32 ochre=M(PLASTER,0xd9a67d),peach=M(PLASTER,0xdea975),light=M(PAINT,0xf4e6dc),br=M(CONCRETE,0xafa48e),glass=M(GLASSGREY,0x586765),al=M(METAL,0x85887c);
 b.box(center+Z*(z*.5f),{w,l,z},peach);b.box(center+Z*z,{w+.73,l+.66,.39},br);
 b.box(center+Z*.59,{w+.06,l+.07,1.3},M(PLASTER,0xac8372));
 b.box(center+Z*(z+.31),{w+.54,l+.63,.34},ochre);
 for(int s:{-1,1}){
  V a=center+Y*(s*(l*.5+.047f)),dir=X*float(-s);
  for(int floor=0;floor<6;floor++){
   float h=floor*3.36f+2.02f;
   for(int j=0;j<18;j++){
    V p=a+Z*h+dir*((j-8.5f)*3.201f);
    b.rect(p,dir*2.14f,Z*1.515f,glass);
    m.obox(p-Z*.773,dir*2.33,-Y*s*.27,Z*.088,light);
    m.obox(p+Z*.77,dir*2.21,-Y*s*.153,Z*.12,br);
    for(float t:{-1.076f,.0f,1.076f})m.box(p+X*t+Y*s*.039f,{.074,.122,1.578},light);
    d.box(p+Z*.421+Y*s*.024,{2.14,.092,.046},al);
   }
  }
  for(int j=-3;j<=3;j++){
   V start=a+X*(j*9.595f)+Y*.133f*s;
   m.tube(start,start+Z*20.74,.075,br,10);
   for(int k=0;k<6;k++){
    V AC=start+Z*(k*3.36+1.046)+Y*.175*s+X*1.731;
    if((k*3+j)%4!=0){
     m.box(AC,{.884,.457,.586},M(METAL,0xd8d4c6));
     for(int l=-2;l<=2;l++)d.box(AC+Y*.235*s+Z*.094*l,{.772,.047,.042},al);
    }
   }
  }
  for(int j=-2;j<=2;j++)m.tube(a+X*(j*9.635)+Y*(s*.152),a+X*(j*9.635)+Y*(s*.152)+Z*(z-.133),.063,br,8);
 }
 for(float x:{1021.46f,1081.14f})for(float y:{862.018f,874.66f})b.box({x,y,.17},{.71,.88,2.284},br);
}
