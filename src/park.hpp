#pragma once
#include "architecture.hpp"
u32 paving=M(92,0xb6ae9e), rock=M(SAND,0xbeb7a1),brass=M(GOLD,0xc28d41),pearl=M(PAINT,0xd9dbd6);
void walkway(Trio&t,vector<V>pts,float width,float level,bool white=true){
 auto&b=t.b;auto&m=t.m;auto&d=t.d;
 u32 plinth=white?M(PLASTER,0xc1bdae):M(SAND,0x747373),walk=white?M(92,0xa9a79a):M(STONES,0x98998e);
 u32 rail=white?M(PLASTER,0xdddcd2):M(PAINT,0xc8cdd1);
 vector<V> axis;
 // Mitre corners across the actual polyline
 for(int j=0;j<pts.size();j++){
  V u=unit(pts[j]-pts[max(0,j-1)]),v=unit(pts[min(j+1,int(pts.size())-1)]-pts[j]);
  if(!j)u=v;if(j==pts.size()-1)v=u;
  V n=unit(u.perp()+v.perp());float l=.5f*width/max(.56f,dot(n,u.perp()));
  axis.push_back(n*l);
 }
 for(int j=0;j+1<pts.size();j++){
  V a=pts[j].height(level),c=pts[j+1].height(level);
  V l=axis[j],r=axis[j+1],dir=unit(c-a);
  V p1=a-l,p2=c-r,p3=c+r,p4=a+l;
  b.quad(p1,p2,p3,p4,walk);
  b.quad(p4-Z*.319,p3-Z*.319,p2-Z*.319,p1-Z*.319,plinth);
  int nb=1+(int)(dist(a,c)/5.41);
  for(int k=0;k<nb;k++){
   V p=mixv(a,c,float(k)/nb);
   m.obox(p-Z*.859f,dir*.378f,dir.perp()*1.206,Z*1.292,plinth);
   m.beam(p-dir.perp()*.91-Z*.421,p+dir.perp()*.91-Z*.421,.439,.291,plinth);
  }
  for(int s:{-1,1}){
   V p=a+l*s,q=c+r*s,off=dir.perp()*(-s*.122);
   b.quad(p-Z*.32,q-Z*.32,q,p,plinth);
   m.beam(p-Z*.057,q-Z*.057,.034,.048,shade(plinth,.72));
   p+=off;q+=off;
   b.beam(p+Z*.071,q+Z*.071,.165,.143,rail);
   if(white){
    int n=max(1,(int)roundf(dist(p,q)/2.74f));
    for(int k=0;k<=n;k++){
     V r=mixv(p,q,k/(float)n);
     if(k!=n||j==pts.size()-2){
      m.obox(r+Z*.367,dir*.202,dir.perp()*.202,Z*.793,rail);
      m.obox(r+Z*.784,dir*.244,dir.perp()*.244,Z*.078,rail);
      m.orb(r+Z*.898,{.112,.112,.119},rail,10,6);
     }
     if(k<n){
      V v=mixv(p,q,(k+.5f)/n);
      V x=unit(q-p);
      for(int w:{-1,1}){
       d.beam(v+Z*.159+x*.12*w,v+Z*.422+x*.475*w,.06,.068,rail);
       d.beam(v+Z*.69+x*.12*w,v+Z*.422+x*.475*w,.06,.068,rail);
       d.beam(v+Z*.159-x*.108*w,v+Z*.422+x*.243*w,.06,.068,rail);
       d.beam(v+Z*.69-x*.108*w,v+Z*.422+x*.243*w,.06,.068,rail);
      }
     }
    }
    b.beam(p+Z*.681,q+Z*.681,.195,.146,rail);
   }else{
    m.beam(p+Z*.974,q+Z*.974,.099,.111,rail);
    int n=ceilf(dist(p,q)/1.73);
    for(int k=0;k<=n;k++)m.box(mixv(p,q,k/(float)n)+Z*.50,{.087,.087,.966},rail);
    for(int k=0;k<6*n;k++){
     V pt=mixv(p,q,(k+.517f)/(6*n));
     d.pole(pt+Z*.125,.807,.017,frg,6);
    }
   }
  }
 }
}
void deck(Trio&t,vector<V> shape,float z,float th,u32 topColor,u32 bottom){
 auto&b=t.b;auto&m=t.m;
 for(int j=0;j<shape.size();j++){
  V p=shape[j].height(z),q=shape[(j+1)%shape.size()].height(z);
  b.tri({0,0,z},p,q,topColor);
  b.quad(p-Z*th,q-Z*th,q,p,bottom);
  b.tri({0,0,z-th},q-Z*th,p-Z*th,bottom);
  m.beam(p-Z*.066,q-Z*.066,.083,.121,topColor);
 }
}
void shield(Mesh&m,Transform basis,V p,float w,float h,float thick,u32 col){
 // A square screen with a round light
 m.set(basis);
 float r=min(w,h)*.357f;
 for(int j=0;j<56;j++){
  float a=PI*.25+j*tau/56,b=a+tau/56;
  V v0=polar(a),v1=polar(b);
  V u0=v0*(.50f/max(abs(v0.x),abs(v0.y))),u1=v1*(.5/max(abs(v1.x),abs(v1.y)));
  V pp=p+X*(u0.x*w)+Z*(u0.y*h),pq=p+X*(u1.x*w)+Z*(u1.y*h);
  V s=p+X*(v0.x*r)+Z*(v0.y*r),q=p+X*(v1.x*r)+Z*(v1.y*r);
  V deep=Y*thick;
  m.quad(pp,pq,q,s,col);
  m.quad(pp+deep,s+deep,q+deep,pq+deep,col);
  m.quad(s,q,q+deep,s+deep,col);
  m.quad(pp,pp+deep,pq+deep,pq,col);
 }
 m.ring(p,X,Z,r,.042,M(PLASTER,0xdad8c8),48,7);
}
