#include "scenery.hpp"
struct TreeInfo{float x,y,h,sp,scale,angle,light,var;};
map<pair<int,int>,float> elev;
struct Node{V p;float r;};
struct Bone{V a,b;float r1,r2;int depth;};
struct Clump{V p;float r;V axis;float ao;};
u32 bark(int t){
 if(t==0||t==7)return M(BARK,0x776859);
 if(t==1)return M(BARKP,0x98846f);
 if(t==3||t==5)return M(BARKM,0x674c3c);
 return M(BOUGH,0x59483b);
}
u32 leafColor(int t){
 switch(t){
  case 0:return choose({0x658032,0x5d782d,0x475f2a,0x556b23,0x698234,0x566d2f,0x697234,0x526427,0x677829});
  case 1:return choose({0xc67934,0xd18c3a,0xcca044,0xb2773d,0xbe7934,0xc98538,0xc79242,0xba6530,0x9b742d});
  case 2:return choose({0xd5a62c,0xedbe39,0xd7b13c,0xc6a539,0xdba423,0xf5b934,0xd7ae4b,0xc7ab39});
  case 3:return choose({0x97411c,0xb6561b,0xb96326,0xcd7123,0x975120,0xa4461b,0x865025});
  case 4:return choose({0x6f8537,0x799439,0x989d3d,0xa19939,0xa4a749});
  case 5:return choose({0x384e25,0x355237,0x4d693d,0x25462e,0x334632,0x546a37});
  case 6:return choose({0xbb3b14,0xb03518,0xc35020,0xc8421b,0xae2e0b,0xb3551a});
  case 7:return choose({0x4c5a1d,0x546825,0x3c581b,0x637b28,0x556b20});
  case 8:return choose({0x506721,0x6c8120,0x718127,0x445923});
  default:return choose({0x784023,0x7d2c19,0x8c321a,0xa43819});
 }
}
struct Tree{
 int t,variant;vector<Bone> wood;vector<Clump> buds;
 float H=12.f,crown=4,base=4.4f,ct=8;
 bool bush=false,pine=false,willow=false;
 V origin=O;
 void grow(V a,V b,float r,float end,int layer=0){wood.push_back({a,b,r,end,layer});}
 void bud(V p,float r,V axis,float ao){buds.push_back({p,r,axis,ao});}
 void build(int type,int id){
  sr=randHash(type,id,4404);t=type;variant=id;
  bush=t>=7;pine=t==3||t==5;willow=t==4;
  crown=rr(.935,1.10)*(t==1?4.72:t==0?4.93:t==2?3.9:t==3?2.45:t==4?4.35:t==5?2.76:bush?6.06:4.8);
  base=bush?.22f:pine?2.7f:t==1?4.4f:3.4f;
  ct=bush?5.3f:pine?7.2f:t==1?8.26f:7.8f;
  V drift=polar(rr(0,tau),rr(.25,.78));
  V p=V(0,0,-.17);
  float thick=t==1?.255f:t==0?.23f:pine?.181f:bush?.55f:.208f;
  float r=thick*1.6f;
  int limbs=pine?12:7;
  float height=pine?11.8:(t==1?7.2:8.7);
  for(int j=1;j<=limbs;j++){
   float z=height*powf(j/float(limbs),1.53f);
   float nz=z/height;
   float rad=thick*(1.025f-powf(nz,1.32f)*.835f);
   V q=Z*z+drift*nz+polar(j*1.745f+variant,.096f*sqrtf(nz));
   grow(p,q,r,rad);p=q;r=rad;
  }
  for(int k=0;k<8;k++){
   float a=tau*k/8+rr(-.19,.19);
   grow(Z*.139f,polar(a,rr(.52,.92),-.075f),thick*.68f,.03f,1);
  }
  if(pine){
   for(int j=0;j<21;j++){
    float q=float(j)/21;
    float z=base+q*(11.86-base);V stem=Z*z+drift*(z/height);
    for(int k=0;k<5;k++){
     float az=1.25663f*k+.285f*j+rr(-.24,.24);
     float reach=crown*powf(1-q,.71f)*rr(.66,1.1);
     V dir=polar(az);
     V tip=stem+dir*reach+Z*rr(-.49,.62),mid=(stem+tip)*.5f-Z*.24;
     grow(stem,mid,.05f*(1-q)+.01,.026,1);grow(mid,tip,.026,.008,2);
     bud(mixv(mid,tip,.54f),(.41+.29*reach)*rr(.74,1.1),dir+Z*rr(-.25,.25),.8f+.17f*q);
     if(k%2==0)bud(mixv(stem,mid,.75),.36+reach*.22,polar(az+.66),.65f+.27f*q);
    }
   }bud(drift+Z*11.68,.64,Z,.95);
  }else{
   int num=t==1?9:bush?10:12;
   float al0=rr(0,tau);
   for(int j=0;j<num;j++){
    float k=(j+.26f)/num;
    float ang=al0+j*2.399963f+rr(-.27,.27);
    float h=base+(height-base)*k*.99f;
    float radius=crown*sqrtf(1-k*k)*rr(.67f,.98f);
    V from=Z*(bush?1.12f:h*.755f)+drift*k*.68f;
    V end=polar(ang,radius,base+(.18f+.76f*k)*(11.35f-base)+rr(-.56,.54));
    if(bush)end.z=2.28+8.1f*k;
    if(willow)end.z=6.9f+k*3.4f;
    V pt[5]={from};V side=polar(ang+1.57f);
    for(int m=1;m<=4;m++){
     float a=m*.25f;
     V q=mixv(from,end,a)+side*rr(-.39f,.39f)+Z*(.46f*sinf(PI*a)+rr(-.32f,.32f));
     float w=thick*(1.f-.35f*k)*.652f;
     grow(pt[m-1],q,w*(1.04f-a+.243f),w*(1.04f-a+.055f),1+(m>=3));
     pt[m]=q;
    }
    int ns=bush?4:6;
    for(int l=0;l<ns;l++){
     float kk=float(l)/ns;
     V a=pt[1+l*3/ns];
     float aa=ang+(l%2?1:-1)*rr(.32,1.47);
     V dir=polar(aa);
     V tip=mixv(a,end,.49f)+dir*rr(.68,1.75)+Z*rr(.05f,1.54f);
     if(t==2)tip.z+=.51;
     if(bush)tip.z-=.71;
     V mid=(a+tip)*.5+side*rr(-.24,.24)+Z*rr(-.31,.24);
     grow(a,mid,.048,.028,2);grow(mid,tip,.029,.009,3);
     float bright=.66f+.18f*kk+.22f*k;
     float size=rr(.89,1.43)*(t==2?.895:bush?1.46:1.04);
     bud(tip,size,unit(tip-mid),bright);
     V extra=mid+polar(aa+rr(-1.59,1.59),rr(.65,1.33),rr(-.18,1.42));
     grow(mid,extra,.024,.006,3);
     bud(extra,size*rr(.59,.87),unit(extra-mid),bright*rr(.88,1.1));
    }
    bud(end,rr(1.02,1.51),unit(end-from),.99f);
   }
  }
  V sum=O;
  for(auto&c:buds)sum+=c.p;
  origin=sum/float(buds.size());
 }
 void card(Mesh&m,V p,V a,V b,V n,V cell,float brightness,u32 material,float depthAO,float bend=.52f){
  V lo=p-(a+b)*.5f,radial=unit(p-origin);
  float ao0=sat(depthAO*rr(.963,1.078));
  u32 tint=shade(material,brightness);
  u32 idx=m.v.size();float weight=bush?.04f:.15f+.048f*p.z;
  m.fx=fxcode(1,weight);
  for(int j=0;j<4;j++){
   float u=(j==1||j==2)?1:0,v=j>1?1:0;
   V pp=lo+a*u+b*v;
   V axis=unit(n+(unit(pp-cell)-n)*bend+Z*.17f+radial*.27f);
   float f=(v-.5f)*.08f;
   m.vert(pp,axis,tint,u,1.f-v,sat(ao0+f));
  }
  m.qidx(idx,idx+1,idx+2,idx+3);
 }
 void drawCrown(int level,Mesh&m){
  int mat=(t==1||t==6)?40:t==2?42:pine?(t==5?47:46):41;
  int mat2=typeMat();
  u32 col=M(mat,0xf3f2f1),col2=M(mat2,0xf7f7f6);
  sr=randHash(t,variant,405);
  if(level>3){
   int n=level==4?7:4;
   if(pine){
    for(int j=0;j<(level==4?5:3);j++){
     float z=base+(j+.53f)*(12-base)/(level==4?5:3);
     V cc=Z*z+origin.xy();
     float width=((13.9-z)/(14.f-base)*1.95f+.35f)*crown;
     for(int k=0;k<(level==4?3:2);k++){
      V a=polar(2.4f*j+k*1.27f,width);
      V b=Z*(level==4?4.25f:5.25f);
      card(m,cc,a,b,unit(a.perp()+Z*.48),cc,.92f,M(62,0xffffff),.93f,.63);
     }
    }
   }else{
    for(int j=0;j<n;j++){
     float az=2.4f*j;
     V q=polar(az,rr(.12f,.41f)*crown,rr(-.2,.23)*crown);
     V center=origin+q;
     V a=polar(az+1.57f,crown*rr(1.54,2.1));
     V b=(Z+polar(az,rr(-.54,.6)))*((12.6-base)*.92f);
     if(j==n-1){b=polar(az,crown*1.86);a=polar(az+1.57f,crown*1.94);center=origin+Z*2.05;}
     card(m,center,a,b,unit(q+Z*.68f),origin,.96,col2,.927,.77f);
    }
   }return;
  }
  if(level==3){
   for(int j=0;j<buds.size();j+=4){
    Clump b=buds[j];
    V axis=unit(b.p-origin);V loc=b.p;
    float s=b.r*rr(2.54f,3.8f);
    float a=atan2f(axis.y,axis.x)+rr(-.74,.74);
    V hor=polar(a+1.57f),f=polar(a);
    V up=unit(Z-f*rr(.16,1.2));
    card(m,loc,hor*s,up*(s*.91),axis,loc,rr(.82,1.05),col2,.91f,.64f);
    card(m,loc+Z*(.19f*s),hor*s,f*(s*.94),unit(axis+Z*.46),loc,rr(.83f,1.02f),col2,.93f,.57f);
   }return;
  }
  for(int j=0;j<buds.size();j++){
   Clump g=buds[j];V center=g.p;
   float ao=sat(g.ao*.7f+len(center-origin)*.064f+.078f);
   float brightness=rr(.83f,1.055f);
   if(pine)brightness*=.98f;
   V n=unit((g.p-origin)*V(1,1,pine?.45f:.9f)+g.axis*.47f);
   float phi=atan2f(n.y,n.x);float r=g.r;
   auto before=sr;
   sr=randHash(j,t*33+variant,891);
   int cnt=level==2?4:level==1?6:8;
   for(int k=0;k<cnt;k++){
    float pitch=rr(-.56,1.34);float a=phi+2.4f*k+rr(-.7,.7);
    V hor=polar(a+1.57),vv=polar(a);
    V normal=vv*cosf(pitch)+Z*sinf(pitch);
    V up=unit(cross(normal,hor));
    V p=center+normal*r*rr(.11,.55);
    float sz=r*rr(1.38,1.96)*(level==2?1.08f:.91f);
    V front=unit(n*.78+normal*.7f+Z*.15);
    if(pine){
     hor=unit(g.axis.xy()+polar(a,.35));if(len2(hor)<.1)hor=X;
     up=unit(hor.perp()+Z*rr(-1.28,1.6));
     sz*=1.14f;
     front=unit(normal*.49f+n*.56f+Z*.44f);
    }
    card(m,p,hor*sz,up*sz*rr(.74,1.12),front,center,brightness*rr(.87,1.07),col2,ao,.46);
   }
   if(level<=1){
    int count=level==0?(bush?7:19):(bush?3:5);
    for(int q=0;q<count;q++){
     float a=rr(0,tau),el=rr(-.84f,1.49f);
     V dir=polar(a,cosf(el),sinf(el));
     V p=center+dir*r*rr(.58,1.09);
     V out=unit(dir*.82f+n*.27f+Z*rr(-.19,.71));
     V hor=polar(a+1.57);
     float spin=rr(-1.55,1.55);
     V up=rotAxis(hor,out,spin);
     float sz=r*rr(.52,.98)*(level==0?1:1.36);
     if(pine)sz*=1.35;
     card(m,p,up*sz,out*sz,unit(n*.43+dir+Z*.25),center,brightness*rr(.86,1.19),col,ao,.39f);
    }
   }
   if(willow){
    int num=level==2?1:4;
    for(int z=0;z<num;z++){
     float a=rr(0,tau);float l=rr(1.9f,4.71f);V p=center+polar(a,r*.78f,-l*.5);
     card(m,p,polar(a+1.57f,rr(.87,1.51)),Z*l+polar(a,.24),unit(n+Z*.25),center,rr(.86,1.11),M(43),.93f,.235f);
    }
   }
   sr=before;
  }
 }
 int typeMat(){return t==1||t==6||t==2?44:pine?62:bush?84:45;}
 void drawWood(int level,Mesh&m){
  sr=randHash(variant,t,307);
  for(auto&b:wood){
   if(level==4&&b.depth>0)continue;
   if(level==3&&b.depth>1)continue;
   if(level==2&&b.depth>2)continue;
   int n=(level==0?13:level==1?10:level==2?7:5)-b.depth*2;
   float h=b.b.z;
   int seg=clamp(n,4,14);
   u32 color=bark(t);
   if(b.depth>1)color=shade(color,.74f);
   bool white=(t<=3||t==5)&&h<1.38;
   m.ao=clamp(.99f-h*.023f,.69f,1.f);
   if(white)color=M(PLASTER2,0xc7c5ae);
   V ax=unit(b.b-b.a);bool thick=b.depth<2;
   m.frustum(b.a-ax*b.r1*.21f,b.b+ax*b.r2*.21f,b.r1,b.r2,color,seg,0,(b.r1+b.r2)*PI,dist(b.a,b.b),-b.b.z);
   if(level==0&&b.depth==0&&h>1.3f){
    for(int k=0;k<3;k++){
     V u=polar(rr(0,tau));V p=mixv(b.a,b.b,rr(.1,.77))+u*(b.r1*.88);
     m.orb(p,V(b.r1*rr(.12,.28),b.r1*.25f,b.r1*.4f),shade(color,.83),7,4);
    }
   }
  }
 }
 void generate(Pack&pack,vector<TreeInfo>&instances){
  float lods[]={0,31,76,176,372,768,1950};
  float slods[]={0,8,24,65,136,208,355};
  float *ds=bush?slods:lods;
  for(int l=0;l<6;l++){
   Mesh leaf(ds[l],ds[l+1],ALPHA|LEAVES),trunk(ds[l],ds[l+1]);
   drawCrown(l,leaf);if(l<5&&(!bush||l<=1))drawWood(l,trunk);
   for(auto&a:instances){
    V center=V(a.x,a.y,hill(a.x,a.y)-.09f);float w=a.h/12.f;
    if(a.x>1260&&a.x<1347&&a.y>643&&a.y<808){
     auto it=elev.find({int(round(a.x*10)),int(round(a.y*10))});
     if(it!=elev.end())center.z+=it->second;
    }
    float d=distRoute(center+Z*a.h*.6f);
    if(d>ds[l+1]+a.h+22&&!(l==2||l==3))continue;
    if(l>=3&&d>ds[l+1]+a.h+22&&bush)continue;
    Transform g(center,polar(a.angle,a.scale*w),polar(a.angle+PI*.5f,a.scale*w),Z*w);
    sr=randHash(int(a.x*121),int(a.y*51),240);
    V tint=rgb(leafColor(t))*a.light;
    if(t==6&&a.x>1275&&a.x<1601&&a.y>808&&a.y<906){
      u32 colors[10]={0x8d3724,0x86402c,0x943c20,0x9b4930,0xa4532a,0x85692d,0x785026,0x922d21,0xaa5428,0x67562e};
      tint=rgb(colors[randHash(int(a.x*10),int(a.y*10),2)%10])*a.light;
    }
    leaf.instance(g,tint,rn());if(!trunk.idx.empty())trunk.instance(g,V(rr(.87,1.12)));
   }
   if(leaf.ins.size())pack.add(leaf);
   if(trunk.ins.size())pack.add(trunk);
  }
 }
};
int main(){
 Pack b("forest");ride(0);ifstream hf("treeheights.dat");float i,j,h;while(hf>>i>>j>>h)elev[{int(round(i*10)),int(round(j*10))}]=h;
 auto items=loadData<TreeInfo>("flora.bin");
 map<pair<int,int>,vector<TreeInfo>> group;
 for(auto&x:items)group[{(int)x.sp,int(x.var)%(x.sp>=7?3:6)}].push_back(x);
 for(auto &k:group){
  Tree t;t.build(k.first.first,k.first.second);t.generate(b,k.second);
 }
}
