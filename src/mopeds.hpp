// Parked campus electric two-wheelers on the lots at the A entrance and the main square.
// Proportions and accessories from a campus still and the autumn rear view 6b06778, photo 3.
namespace Daily {
void parkedEV(Mesh&m,int id,bool hi){
 u32 enamels[]={0xd7d5c7,0x303537,0x747f82,0xb0b8b5,0xd8b8a6,0x536276,0xd4d7d5,0x70978e,0x2a2929,0x747170};
 u32 body=M(ENAMEL,enamels[id%10]),trim=M(STEEL,0xb6b8b3),lens=M(GLASSGREY,0x9ea69f),stop=M(ENAMEL,0x992821),numb=M(PAINT,id%3==0?0xd1b869:0x457879);
 u32 seat=M(LEATHER,id==3?0x553731:0x26272a),tire=M(LEATHER,0x232528);
 bool basket=id%3!=1,caseRear=id%3==2,mirrors=id%2==1||id==6;
 int n=hi?17:9;
 // Small, heavy tyres, pressed disc, front fender and passenger footrest.
 for(int j:{1,-1}){
  V hub(0,j*.527,.228);
  m.tube(hub-X*.054,hub+X*.054,.175,tire,n);
  m.ring(hub,Y,Z,.178,.049,tire,n,hi?7:4);
  m.tube(hub-X*.063,hub+X*.063,j<0?.139:.106,frame,n);
  if(hi){
   m.ring(hub,Y,Z,.135,.014,trim,n,5);
   m.tube(hub-X*.078,hub+X*.078,.09,trim,12);
   for(int k=0;k<6;k++){
    V rad=Z*cosf(k*tau/6)+Y*sinf(k*tau/6);
    m.box(hub+rad*.091,{.138,.017,.017},frame);
   }
  }
  m.ring(hub,Y,Z,.237,.034,j>0?body:graph,n/2+1,6,.374,2.4);
  for(int k:{1,-1}){
   V axle=hub+X*(k*.078);
   m.tube(axle,V(k*.088,j>0?.406:-.384,j>0?.642:.564),.021,trim,6);
   if(j<0)m.tube(axle,V(k*.119,-.087,.239),.023,frame,6);
  }
 }
 m.box({0,.035,.221},{.322,.685,.089},body);
 m.box({0,.048,.269},{.333,.597,.031},graph);
 m.box({0,-.182,.416},{.301,.221,.421},body);
 m.orb({0,-.322,.536},{.186,.343,.13},body,n,hi?7:4);
 m.orb({0,-.306,.663},{.186,.326,.079},seat,n,hi?7:4);
 m.box({0,-.607,.502},{.186,.047,.082},stop);
 m.box({0,-.655,.373},{.207,.024,.126},numb);
 if(hi){
  m.box({0,-.626,.386},{.053,.051,.17},frame);
  for(int i=-2;i<3;i++)m.box({i*.033,-.669,.372},{.015,.006,.041},bone);
 }
 m.oval({0,.333,.22},{0,.431,.879},.15,.084,body,hi?13:7,hi?8:4);
 V bars(0,.342,.973);
 m.tube({0,.443,.56},bars,.044,frame,8);
 m.tube(bars-X*.247,bars+X*.247,.022,trim,7);
 m.orb(bars+Y*.037,{.119,.092,.076},body,n,5);
 m.tube(bars+Y*.096,bars+Y*.14,.057,lens,11);
 for(int j:{1,-1}){
  m.tube(bars+X*j*.171,bars+X*j*.303-Y*.041,.024,tire,6);
  if(hi&&mirrors){
   V tip=bars+V(.245*j,.023,.212);
   m.tube(bars+X*.157*j,tip,.01,frame,5);
   m.orb(tip,{.072,.031,.052},body,8,5);
   m.orb(tip-Y*.015,{.058,.021,.043},lens,7,4);
  }
  m.beam({j*.115,-.122,.192},{j*.134,-.24,.014},.028,.023,frame);
  if(hi)m.tube({j*.189,-.361,.538},{j*.193,-.223,.528},.008,trim,6);
  m.beam({j*.131,-.433,.541},{j*.134,-.624,.771},.023,.026,trim);
 }
 if(caseRear){
  m.orb({0,-.637,.826},{.209,.172,.137},frame,n,hi?7:4);
  m.orb({0,-.64,.884},{.206,.182,.104},body,n,hi?7:4);
  m.box({0,-.816,.861},{.171,.03,.045},stop);
 }else{
  m.orb({0,-.614,.776},{.155,.061,.071},seat,9,5);
 }
 if(basket){
  V c(0,.574,.628);
  m.box(c,{.329,.258,.038},graph);
  for(int j:{1,-1}){
   for(int k:{0,1}){
    V u=k?X*.179:Y*.142,v=(k?Y*.142:X*.179)*j;
    V q=c+Z*.22+v;
    m.beam(q-u,q+u,.02,.024,graph);
    for(int l=0;l<(hi?6:2);l++){
     V off=v+u*(l/(hi?2.5f:.5f)-1);
     m.tube(c+off*.852,c+Z*.22+off,.009,graph,4);
    }
   }
  }
  if(id==2||id==6||id==0)m.orb(c+Z*.172,{.123,.129,.129},id==2?M(ENAMEL,0xa65540):bone,9,6);
 }
}
}
