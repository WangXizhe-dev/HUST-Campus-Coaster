#include "geometry.hpp"
constexpr float gauge=.627f,radius=.0645f;
u32 inox=M(CHROME,0xe0dfde), spine=M(DARKIRON,0x303637), rep=M(TRACKRED,0xa33220),bright=M(TRACKRED,0xc94529),cast=M(PAINT,0x233635),dark=M(DARKIRON,0x192f35),perla=M(STEEL,0xafbdc4),yellow=M(GOLD,0xe6a13a);
void section(Mesh&m,float from,float to,int div,int seg,int type,int dir){
 int base=m.v.size();
 for(int i=0;i<=div;i++){
  float s=mixf(from,to,float(i)/div);
  auto q=ride(s);V origin=q.p+q.r*(gauge*dir);
  if(!dir)origin-=q.u*.349f;
  float rad=dir?radius:.135f;
  for(int j=0;j<=seg;j++){
   float a=tau*j/seg;
   V no=q.r*cosf(a)+q.u*sinf(a);
   u32 col=dir?inox:spine;
   if(dir&&sinf(a)<-.54f)col=M(STEEL,0x6a747b);
   u32 k=m.vert(origin+no*rad,no,col,a*rad,s-from);
   if(i&&j)m.qidx(k-seg-2,k-1,k,k-seg-1);
  }
 }
}
void makeTie(Mesh&m,int lod,int type){
 u32 red=type?M(TRACKRED,0xa63522):rep;
 if(lod>=2){
  m.beam({-gauge,0,-.061},{0,0,-.3},.141,.124,red,Z,31);
  m.beam({0,0,-.3},{gauge,0,-.061},.141,.124,red,Z,31);return;
 }
 vector<V> left={{-.714,0,-.063},{-.674,0,-.032},{-.575,0,-.032},{-.54,0,-.069},{-.169,0,-.192},{0,0,-.201}};
 vector<V> right={{.169,0,-.192},{.54,0,-.069},{.575,0,-.032},{.674,0,-.032},{.714,0,-.063},{.707,0,-.139},{.57,0,-.176},{.183,0,-.326},{.09,0,-.37},{0,0,-.38},{-.09,0,-.37},{-.183,0,-.326},{-.57,0,-.176},{-.707,0,-.139}};
 vector<V> upper=left;upper.insert(upper.end(),right.begin(),right.begin()+5);
 vector<V> lower={{-.707,0,-.139},{-.67,0,-.149},{-.57,0,-.176},{-.528,0,-.193},{-.16,0,-.341},{0,0,-.38},{.16,0,-.341},{.528,0,-.193},{.57,0,-.176},{.67,0,-.149},{.707,0,-.139}};
 V w=Y*.059;
 for(int k=0;k<10;k++){
  V a=upper[k],b=upper[k+1],c=lower[k+1],d=lower[k];
  m.quad(a-w,b-w,b+w,a+w,red);
  m.quad(d+w,c+w,c-w,d-w,red);
  for(float sign:{-1.f,1.f}){
   V v=w*sign;
   m.quad(a+v,b+v,c+v,d+v,red,0,0,0,0,Y*sign);
   if(!lod){
    m.beam(a+v,b+v,.012,.014,bright);
    m.beam(d+v,c+v,.013,.012,shade(red,.84f));
   }
  }
 }
 m.quad(upper[0]-w,upper[0]+w,lower[0]+w,lower[0]-w,red);
 m.quad(upper.back()+w,upper.back()-w,lower.back()-w,lower.back()+w,red);
 for(int sign:{-1,1}){
  V c=X*(gauge*sign);
  m.box(c-Z*.078,{.162,.184,.053},red);
  for(float q:{-.305f,.305f}){
   V p(q,sign*.057f,-.196f);
   if(!lod){
    m.tube(p,p+Y*(.013f*sign),.026,spine,10,2);
    m.tube(p+Y*(.013f*sign),p+Y*(.031f*sign),.018,perla,6,2);
   }
  }
 }
 m.box({0,0,-.241},{.235,.19,.076},red);
 if(!lod){
  m.ring({0,0,-.349},X,Z,.136,.013,shade(red,.7f),15,4);
  for(int sign:{-1,1}){
   V a{sign*.102f,-.012,-.197};
   m.pole(a,.021,.015,perla,6);
  }
  if(type){
   m.box({0,0,-.193},{.162,.182,.04},yellow);
  }
 }
}
#include "carriage.hpp"
float L;
void railMeshes(Pack& b){
 Mesh nearA[2]={Mesh(0,16,TRAJECTORY),Mesh(0,16,TRAJECTORY)}, mid(16,87,TRAJECTORY),far(87,945,TRAJECTORY);
 makeTie(nearA[0],0,0);makeTie(nearA[1],0,1);makeTie(mid,1,0);makeTie(far,2,0);
 int count=roundf(L/1.26f);float step=L/count;
 Mesh pipes(0,72,TRAJECTORY),pipes2(72,390,TRAJECTORY),pipes3(390,1520,TRAJECTORY);
 for(int i=0;i<count;i++){
  float s=step*i;
  Track q=ride(s);Transform t(q.p,q.r,q.f,q.u);
  V tint=V(rr(.96f,1.03f));nearA[(i%8==0)?1:0].instance(t,tint);mid.instance(t,tint);far.instance(t,tint);
  if(i%16==0){
   float t1=min(s+16*step,L);
   for(int dir:{-1,0,1}){
    section(pipes,s,t1,59,dir?24:16,0,dir);
    section(pipes2,s,t1,19,10,0,dir);
    section(pipes3,s,t1,5,4,0,dir);
   }
   for(float h:{s,s+8*step})if(h<L){
    auto r=ride(h);
    V p=r.p-r.u*.349f;
    pipes.tube(p-r.f*.033,p+r.f*.033,.154,cast,12);
    for(int w:{-1,1}){
     V rr=r.p+r.r*(gauge*w);
     pipes.tube(rr-r.f*.009,rr+r.f*.009,.0655,perla,12);
    }
    for(int j=0;j<8;j++){
     float a=tau*j/8;
     V point=p+(r.r*cosf(a)+r.u*sinf(a))*.145;
     pipes.tube(point-r.f*.049,point+r.f*.048,.013,perla,6);
    }
   }
   b.add(pipes);b.add(pipes2);b.add(pipes3);
  }
 }
 b.add(nearA[0]);b.add(nearA[1]);b.add(mid);b.add(far);
}
void brake(Pack&pack){
 // The open line has paired eddy-current fins and two rubber-capped buffers beyond the stopping point.
 Mesh m(0,241,TRAJECTORY);
 for(float s=L-40.32;s<L-.65;s+=1.26){
  auto q=ride(s);m.set(Transform(q.p,q.r,q.f,q.u));
  for(float sign:{-1.f,1.f}){
   m.box({sign*.169f,0,-.317},{.172,.921,.146},cast);
   m.box({sign*.169f,0,-.241},{.116,.818,.131},M(STEEL,0xb0a893));
   m.box({sign*.169f,0,-.187},{.063,.771,.055},yellow);
   for(float h:{-.357f,.357f})m.pole({sign*.219f,h,-.279},.098,.023,perla,6);
  }
 }
 auto c=ride(L);m.set(Transform(c.p,c.r,c.f,c.u));
 m.beam({0,0,-.349},{0,2.329,-.349},.253,.269,spine);
 for(float j:{-1.f,1.f}){
  m.tube({gauge*j,0,0},{gauge*j,2.376,0},radius,inox,24);
  for(float k:{.01f,1.26f,2.331f})m.beam({gauge*j,k,-.069},{0,k,-.321},.169,.126,rep);
  m.beam({gauge*j,1.965,-.12},{gauge*j,2.41,.335},.153,.184,cast);
  m.tube({gauge*j,2.126,.238},{gauge*j,2.26,.238},.129,dark,14);
 }
 m.box({0,2.45,.131},{1.647,.189,.29},rep);
 for(int j=-3;j<=3;j++)m.beam({j*.21f-.069f,2.34,.009},{j*.21f+.069f,2.34,.239},.069,.026,yellow,Y);
 m.pole({0,2.33,-2.14},1.793,.168,cast,12);
 m.reset();pack.add(m);
}
bool clash(V a,V b,float s){
 V ab=b-a;float r=1/max(.01f,len2(ab));
 for(int i=0;i<trk.size();i+=10){
  const auto&t=trk[i];
  if(abs(s-t.d)<8)continue;
  V p=t.p+t.u*1.1;
  if(len2(a+ab*sat(dot(p-a,ab)*r)-p)<8.7f)return true;
 }
 return false;
}
#include "foundations.hpp"
// Triangulated under-deck for the clear span above the main portal.
void deck(Parts&part,float start,float stop){
 int intervals=2*int(ceilf((stop-start)/7.512f));
 vector<V> left,right,bottom;
 for(int j=0;j<=intervals;j++){
  float t=j/float(intervals);
  auto q=ride(mixf(start,stop,t));
  V p=q.p-q.u*.514;
  V side=unit(q.r.xy());
  auto&m=part.at(p,1350,TRAJECTORY,0,45);
  auto&d=part.at(p,224,TRAJECTORY,0,45);
  left.push_back(p-side*.739-Z*.252);
  right.push_back(p+side*.739-Z*.252);
  bottom.push_back(p-Z*(.59+4.19*powf(sinf(PI*t)*sinf(PI*t),.545f)));
  m.tube(left[j],right[j],.109,cast,8);
  m.tube(p+Z*.102,p-Z*.264,.181,spine,10);
  if(j==0)continue;
  m.tube(bottom[j-1],bottom[j],.163,cast,10);
  for(auto*v:{&left,&right}){
   V a=(*v)[j-1],b=(*v)[j];
   m.tube(a,b,.137,cast,10);
   V l=j%2?a:b,e=bottom[j%2?j:j-1];
   m.tube(l,e,.094,cast,8);
   d.tube(e,mixv(e,l,.088f),.117,spine,9);
   if(j%2)m.tube(b,bottom[j],.064,cast,8);
   if(j==1||j==intervals)m.tube(j==1?a:b,bottom[j==1?0:j],.121,cast,8);
  }
  m.tube(left[j],right[j-1],.057,cast,7);
 }
}
// A single curved box girder carries the lower turn across the traffic lanes.
// Keep all supports on the pedestrian side of the curb.
void lowerDeck(Parts&part,FILE*f,float start){
 float stop=L-7.128f;
 if(L<4000||ride(stop).p.y>-25||ride(stop).p.x>1||ride(stop).p.x<-11)return;
 auto section=[&](float s,int u,int v){
  auto q=ride(s);float t=s-start,r=stop-s;
  float w=(v==0?.342f:.196f);
  float h=(v==0?.424f:.64f+min(sat(t/14),sat(r/25))*1.088f);
  h=v?mixf(h,.606f,smooth((t-28.f)/11.f)):h;
  return q.p-q.u*h+q.r*(w*u);
 };
 int n=int(ceilf((stop-start)/.724));
 for(int j=0;j<n;j++){
  float s=mixf(start,stop,j/float(n)),w=mixf(start,stop,(j+1.f)/n);
  auto&m=part.at(ride(s).p,1300,TRAJECTORY);
  for(int a:{1,-1}){
   V p=section(s,a,0),q=section(w,a,0),d=section(s,a,1),e=section(w,a,1);
   m.quad(p,q,e,d,cast);
   m.tube(d,e,.051,spine,7);
   m.tube(p,q,.073,cast,8);
   if(j%3==0)m.beam(p,d,.068,.094,spine);
  }
  for(int v:{0,1})m.quad(section(s,-1,v),section(s,1,v),section(w,1,v),section(w,-1,v),spine);
 }
 for(int j=0;j<3;j++){
  float s=stop+5.88f*j;
  auto q=ride(s);V p=q.p-q.u*.48f;
  V at=p.xy();if(!j)at.y=-28.845;
  if(clash(p,at,s))continue;
  auto pad=foundations::solve(p,at,.131,s);
  foundations::log(s,p,at,pad);
  if(!pad.fine)continue;
  at=pad.p;
  auto&m=part.at(p,980,TRAJECTORY);
  m.tube(at,p,.128,cast,12);
  m.pole(at-Z*.2,.383,.292,M(CONCRETE,0xaaa79a),12);
  m.pole(at+Z*.18,.078,.217,spine,12);
  m.beam(p-q.r*.386,p+q.r*.386,.384,.229,spine);
  fwrite(&at,sizeof(at),1,f);
 }
}
void overRoad(Parts&part,float start,float end){
 auto&span=part.at(ride((start+end)*.5f).p,1080,TRAJECTORY,0,84);
 auto slice=[&](float s,int side,bool low){
  auto pose=ride(s);
  float w=sat((s-start)/(end-start));
  float taper=powf(max(0.f,sinf(PI*w)),.85f);
  float dept=.777f+.718f*taper;
  return pose.p-pose.u*(low?dept:.403f)+pose.r*(side*(low?.139f:.289f));
 };
 for(int i=0;i<96;i++){
  float s=mixf(start,end,i/96.f),q=mixf(start,end,(i+1)/96.f);
  for(int j:{-1,1}){
   V a=slice(s,j,false),z=slice(q,j,false),c=slice(q,j,true),d=slice(s,j,true);
   span.quad(a,d,c,z,spine);
   span.tube(d,c,.051,cast,7);
   if(i%2==0)span.tube(a,d,.026,cast,6);
  }
  for(bool j:{true,false})span.quad(slice(s,-1,j),slice(s,1,j),slice(q,1,j),slice(q,-1,j),cast);
 }
}
void layout(Pack&b){
 foundations::init();
 Parts part(b);
 overRoad(part,4028.45f,4088.93f);
 // The rail above the junction spans freely between the verges. Likewise keep
 // the two zebra crossings and turning path below the first leg clear.
 overRoad(part,4715.15f,4756.73f);
 overRoad(part,3902.45f,3932.69f);
 auto source=loadData<Track>("support-spacing.bin");
 FILE*f=fopen("feet.bin","wb");float last=-1;
 for(float s=4;s<L-2;){
  auto q=ride(s);V u=q.u,F=q.f,p=q.p-u*.497f;
  float h=p.z,spacing=h<3?6.3f:h<11?10.08f:h<25?13.86f:17.64f;
  // Preserve every validated footing outside this stretch, including the east lake.
  if(s>=4173.f&&s<4420.f){
   auto k=source[round(s*(source.size()-1)/L)];
   float alt=k.p.z-k.u.z*.497f;
   spacing=alt<3?6.3f:alt<11?10.08f:alt<25?13.86f:17.64f;
  }
  float ss=s;s+=spacing;
  if(p.x>1656&&p.x<1694&&abs(p.y-1070.45f+.285f*(p.x-1673.33f))<4.36f)continue;
  // Keep the full width of Yudai Bridge clear of gantries and columns.
  // A continuous tapered spine follows the rails, with abutments outside the deck.
  if(ss>4030.f&&ss<4085.f)continue;
  if((ss>4716&&ss<4752)||(ss>3903&&ss<3931))continue;
  if(p.y< -26&&p.x>-26&&p.x<17&&h<11)continue;
  if(p.x>312&&p.x<330&&p.y>51&&p.y<86)continue;
  V flatR=unit(q.r.xy());float rad=min(.295f,.085f+.0041f*h);
  Mesh &m=part.at(p,1350,TRAJECTORY,0,40);
  Mesh &hi=part.at(p,140,TRAJECTORY,0,40);
  V foot=p.xy();int lr=(q.bank<0?-1:1);
  bool vee=h>18||fabsf(q.bank)>.61f&&h>5;
  float angle=h>18?min(8.7f,h*.14f):min(3.f,h*.27f);
  int present=0;V baseFoot[2];
  for(int j=0;j<(vee?2:1);j++){
   V at=foot;
   if(vee)at+=flatR*(angle*(j==0?lr:-lr));
   if(at.y< -22.f&&at.y> -93&&at.x> -220){
    if(p.x<23&&p.x> -23)continue;
    if(p.y< -30.f&&h<14){
     if(p.x<23||p.y<-43.1)continue;
     at.y=-27.414;at.x=p.x+4;
    }else{
     at.y=p.y< -25?-25.26f+j*2.36f:at.y;
     if(at.x>74&&at.x<101)at.x=at.x<87?72.451f:102.24f;
    }
   }
   if(h<6&&p.y<-20)continue;
   if(h>5&&fabsf(p.x+26)<15&&p.y>392&&p.y<444)continue;
   if(fabsf(at.x)<24.f&&at.y> -32&&at.y<16&&h>10)continue;
   if(at.x>370&&at.x<400&&at.y>270&&at.y<313){
    V edge[]={{365.02,288.91},{373.9,280.14},{382,289.27},{388.4,286.77},{390.94,293.53},{397,294.6},{394.4,311.6}};
    for(int k=0;k<6;k++){
     V ab=edge[k+1]-edge[k];
     V pos=edge[k]+ab*sat(dot(at-edge[k],ab)/len2(ab));
     if(dist(pos,at)<2.11)at=pos+unit(at-pos)*2.23;
    }
   }
   if(clash(p,at,ss))continue;
   auto pad=foundations::solve(p,at,rad,ss);
   V guessed=at;at=pad.p;
   if(p.x>938&&p.x<1285&&p.y>851&&p.y<900){
    static vector<V> cuts;
    if(!cuts.size()){int n;ifstream f("slope.txt");f>>n;cuts.resize(n);float padw;for(auto&v:cuts)f>>v.x>>v.y>>v.z>>padw;}
    int ii=clamp(int(round((p.x-668.8f)/1.0275f)),0,(int)cuts.size()-1);at=V(p.x,p.y,cuts[ii].z);pad.fine=true;
   }
   if(p.x>1276&&p.x<1315&&p.y>652&&p.y<769)at.z=2.21f;
   if(at.x>1525&&h<26&&((at.y>789&&at.y<1152&&fabsf(at.x-(1617+(at.y-850)*.274f))<19&&fabsf(at.y-850)>17&&fabsf(at.y-1070)>6)||
   (at.y>=704&&at.y<823&&fabsf(at.x-(1547+.74f*(at.y-734)))<20)||
   (at.y>171&&at.y<438&&fabsf(at.x-(1766-(at.y-319)*.748f))<20&&fabsf(at.x-1749)>13)))at.z=-3.96;
   pad.p=at;
   foundations::log(ss,p,guessed,pad);
   if(!pad.fine)continue;
   float high=h-at.z;
   V up=unit(p-at);
   if(high<.526){
    if(high>.062f){
     hi.block(at.x,at.y,at.z-.013,.382,.531,.077,spine);
     m.box(mixv(at,p,.5f),{.298,.371,high+.013},cast);
     for(int s:{1,-1})for(int r:{1,-1})hi.pole(at+V(s*.161,r*.231,.056),.033,.017,perla,6);
    }
    baseFoot[present++]=at;fwrite(&at,sizeof(at),1,f);continue;
   }
   V end=at-up*(at.z>.06?.05:1.027);
   m.frustum(end,p,rad*1.11,rad,cast,10,2);
   float depth=at.z>.06?.051:1.12;
   V socket=at-Z*depth;
   m.pole(socket,depth+.242f,rad*2.047f,M(CONCRETE,0xaaa79a),14);
   hi.pole(at+Z*.212,.057,rad*1.754,M(STEEL,0x495153),14);
   hi.frustum(at+up*.261,at+up*min(.524f,high*.5f),rad*1.414,rad*1.14,spine,13);
   if(at.z>3.f){
    m.block(at.x,at.y,at.z-.06,2.52,2.52,.146,M(CONCRETE,0x8e8d81));
    hi.box(at+Z*.096,{1.44,1.45,.055},M(STEEL,0x525854));
   }
   hi.pole(at+Z*.235f,.042f,rad*1.78,spine,12);
   for(int k=0;k<6;k++)hi.pole(at+Z*.26+polar(k*tau/6,rad*1.47),.04,.016,perla,6);
   for(float r=9;r<high-2;r+=9){
    V c=at+up*r;
    m.tube(c-up*.045f,c+up*.045f,rad*1.21f,spine,10);
   }
   baseFoot[present++]=at;
   fwrite(&at,sizeof(at),1,f);
  }
  if(present==0)continue;
  if(last>=0&&ss-last>46&&h>30&&p.y<-20)deck(part,last,ss);
  last=ss;
  Transform tf(p,q.r,q.f,q.u);hi.set(tf);
  hi.box({0,0,.026},{.384,.538,.097},spine);
  hi.box({0,0,.093},{.328,.394,.064},cast);
  hi.tube({0,0,-.263},{0,0,.026},rad*1.11,cast);
  for(int j:{-1,1})for(int k:{-1,1})hi.pole({j*.151f,k*.22f,.065},.034,.021,perla,6);
  hi.reset();
  if(vee&&h>22&&present==2){
   V from=mixv(p,baseFoot[0],.56f),to=mixv(p,baseFoot[1],.56f);
   if(!clash(from,to,ss))m.tube(from,to,rad*.57f,cast,8);
  }
 }

 fclose(f);fclose(foundations::report);
}
int main(){
 Pack b("rails");ride(0);L=trk.back().d;
 railMeshes(b);layout(b);brake(b);car(b);
}
