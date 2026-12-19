#pragma once
#include "geometry.hpp"
#include <utility>
struct Node{V p;float r;float h;Node(V a,float b,float c=0):p(a),r(b),h(c?c:b){}};
template<class T>T spline(T a,T b,T c,T d,float t){
 return b+((c-a)+((a*2-b*5+c*4-d)+(b*3-a-c*3+d)*t)*t)*(.5f*t);
}
struct Sweep{
 vector<Node> data;
 Node at(float t)const{
  float l=sat(t)*(data.size()-1);
  int i=min(int(l),int(data.size())-2);float u=l-i;
  auto &a=data[max(0,i-1)],&b=data[i],&c=data[i+1],&d=data[min((int)data.size()-1,i+2)];
  return {spline(a.p,b.p,c.p,d.p,u),spline(a.r,b.r,c.r,d.r,u),spline(a.h,b.h,c.h,d.h,u)};
 }
 V tangent(float f)const{return unit(at(f+.00058).p-at(f-.00058).p);}
};
template<class Eval,class Col,class FX>void patch(Mesh &m,int n,int k,Eval eval,Col col,FX fx){
 for(int i=0;i<=k;i++)for(int j=0;j<=n;j++){
  float u=float(j)/n,v=float(i)/k;
  V p=eval(u,v),U=eval(min(u+.001f,1.f),v)-eval(max(0.f,u-.001f),v),
    W=eval(u,min(v+.001f,1.f))-eval(u,max(0.f,v-.001f));
  V normal=unit(cross(U,W));
  m.fx=fx(u,v);
  u32 a=m.vert(p,normal,col(u,v),u,v);
  if(i&&j)m.qidx(a-n-2,a-n-1,a,a-1);
 }
 m.fx=0;
}
template<class Eval,class Col>void patch(Mesh &m,int n,int k,Eval eval,Col col){patch(m,n,k,eval,col,[](float,float){return 0u;});}
void pipeSpline(Mesh &m,const Sweep& C,V guide,u32 mat,int n,int k,float ridges=0){
 V side=guide;
 vector<V> tang,uu,vv;
 for(int i=0;i<=k;++i){
  auto t=C.tangent(float(i)/k);
  side=unit(side-t*dot(side,t));
  tang.push_back(t);uu.push_back(side);vv.push_back(unit(cross(t,side)));
 }
 float seed=rr(-5,5);
 auto pos=[&](float a,float t){
   Node p=C.at(t);float v=t*k;int j=min(k-1,int(v));v-=j;
   V u=unit(mixv(uu[j],uu[j+1],v)),w=unit(mixv(vv[j],vv[j+1],v));
   float x=a*tau,off=ridges*(.37f*sin(7*x+sin(28*t+seed))+.187f*cos(17*x+1.9f*cos(7*t+seed))+.43f*sin(4*x-25*t)+.104f*sin(11*x+t*250+seed));
   return p.p+(u*(p.r*cos(x))+w*(p.h*sin(x)))*(1+off);
 };
 patch(m,n,k,pos,[&](float x,float t){return shade(mat,1+ridges*(.52f*sin(x*26+sin(t*22+seed))+.46f*cos(x*50+t*8)+.33f*sin(t*73)));});
}
void taper(Mesh&m,V anchor,V control,V tip,float r0,float r1,u32 color,int n=7,int k=9){
 V t=unit(tip-anchor),u=unit(cross(t,abs(t.z)>.74?Y:Z));
 patch(m,n,k,[&](float w,float s){
    V p=mixv(mixv(anchor,control,s),mixv(control,tip,s),s);
    V tangent=unit(mixv(control-anchor,tip-control,s));
    V v=unit(cross(tangent,u));
    return p+(v*sin(w*tau)+cross(v,tangent)*cos(w*tau))*mixf(r0,r1,s);
 },[&](float x,float t){return color;});
}
