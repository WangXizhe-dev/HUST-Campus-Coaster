#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cassert>
#include <algorithm>
#include <array>
#include <tuple>
#include <vector>
#include <map>
#include <string>
#include <fstream>
#include <iostream>
#include <random>
#include <unordered_map>
#include <functional>
#include <chrono>
#include <numeric>
#include <filesystem>
using namespace std;
using u32=uint32_t;
using u64=uint64_t;
using u8=uint8_t;
using f32=float;
constexpr double campus_pi=3.14159265358979323846264338327950288;
constexpr float PI=campus_pi,tau=2*campus_pi,deg=campus_pi/180;
struct V {
 float x=0,y=0,z=0;
 constexpr V(){}
 constexpr V(float v):x(v),y(v),z(v){}
 constexpr V(float x,float y,float z=0):x(x),y(y),z(z){}
 inline V operator+(const V &p)const{return {x+p.x,y+p.y,z+p.z};}
 inline V operator-(const V &p)const{return {x-p.x,y-p.y,z-p.z};}
 inline V operator*(const V &p)const{return {x*p.x,y*p.y,z*p.z};}
 inline V operator*(float f)const{return {x*f,y*f,z*f};}
 inline V operator/(float f)const{return {x/f,y/f,z/f};}
 inline V operator/(const V &p)const{return {x/p.x,y/p.y,z/p.z};}
 inline V operator-()const{return {-x,-y,-z};}
 inline V &operator+=(const V&p){x+=p.x;y+=p.y;z+=p.z;return *this;}
 inline V &operator-=(const V&p){x-=p.x;y-=p.y;z-=p.z;return *this;}
 inline V &operator*=(float s){x*=s;y*=s;z*=s;return *this;}
 inline float &operator[](int i){return (&x)[i];}
 inline const float &operator[](int i)const{return (&x)[i];}
 V xy()const{return {x,y,0};}
 V height(float h)const{return{x,y,h};}
 V perp()const{return{-y,x,0};}
 V rot(float a)const{float c=cosf(a),s=sinf(a);return{c*x-s*y,c*y+s*x,z};}
};
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),O(0,0,0);
inline V operator*(float f,V v){return v*f;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len2(V v){return dot(v,v);}
inline float len(V v){return sqrtf(dot(v,v));}
inline V unit(V v){return v*(1.f/sqrtf(max(1.e-16f,len2(v))));}
inline float dist(V a,V b){return len(a-b);}
inline V vmin(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V vmax(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline V polar(float a,float l=1.f,float z=0){return{cosf(a)*l,sinf(a)*l,z};}
inline V rotAxis(V v,V axis,float a){return v*cosf(a)+cross(axis,v)*sinf(a)+axis*dot(axis,v)*(1.f-cosf(a));}
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float smooth(float u){u=sat(u);return u*u*(3.f-2.f*u);}
inline float mixf(float a,float b,float t){return a+(b-a)*t;}
inline V mixv(V a,V b,float t){return a+(b-a)*t;}
inline double clocknow(){using namespace chrono;return duration<double>(steady_clock::now().time_since_epoch()).count();}
inline V rgb(u32 c){return V((c>>16)&255,(c>>8)&255,c&255)/255.f;}
inline u32 bt(float x){return u32(sat(x)*255.f+.5f);}
inline u32 hexcol(V c){return bt(c.x)<<16|bt(c.y)<<8|bt(c.z);}
inline u32 nmcode(V n,float ao){return bt(n.x*.5f+.5f)|(bt(n.y*.5f+.5f)<<8)|(bt(n.z*.5f+.5f)<<16)|(bt(ao)<<24);}
inline u32 shade(u32 c,float k){return hexcol(rgb(c)*k)|(c&0xff000000);}
inline u32 blend(u32 a,u32 b,float t){return hexcol(mixv(rgb(a),rgb(b),t))|(a&0xff000000);}
struct Fs{V v;float f;};
struct Vec4{float x,y,z,w;};
struct Transform{
 V p=O,x=X,y=Y,z=Z;
 Transform(){}
 Transform(V pos,float angle=0):p(pos),x(polar(angle)),y(x.perp()),z(Z){}
 Transform(V pos,V a,V b,V c):p(pos),x(a),y(b),z(c){}
 V dir(V d) const{return x*d.x+y*d.y+z*d.z;}
 V at(V d)const{return p+dir(d);}
 V inv(V v)const{v-=p;return{dot(v,x),dot(v,y),dot(v,z)};}
 Transform then(Transform t)const{return {at(t.p),dir(t.x),dir(t.y),dir(t.z)};}
};
struct Inst{
 Fs x,y,z,p; Vec4 extra;
 Inst()=default;
 Inst(Transform t,V tint=V(1),float prop=0,Vec4 ex={}):x{t.x,tint.x},y{t.y,tint.y},z{t.z,tint.z},p{t.p,prop},extra(ex){}
};
struct Vertex{V p;u32 n;float u,v;u32 c,fx;};
struct Camera {V pos,r,f,u;float tanfov,t,speed,d;V rail,rx,ry,rz;float tilt,pad[3];};
struct Track {V p,r,f,u;float speed,t,bank,d;};
static_assert(sizeof(Vertex)==32 && sizeof(Inst)==80 &&sizeof(Camera)==128&&sizeof(Track)==64);
enum BatchFlags {ALPHA=1,WATER=2,NOCAST=4,ONLYSHADOW=8,LEAVES=16,NOREFL=32,INTERIOR=64,TRAJECTORY=128,TRAIN=256,ACTOR=512,TERRAIN=1024,DECALS=2048,GLASS=4096,FXONLY=8192};
struct BatchHeader{
 u32 nv,ni,instances,flags;
 float nearD,farD;
 V mid;float rad;
};
static_assert(sizeof(BatchHeader)==40);
template<class T>vector<T> loadData(string path){
 FILE* fp=fopen(path.c_str(),"rb");if(!fp){cerr<<"cannot read "<<path<<"\n";exit(3);}
 fseek(fp,0,SEEK_END);size_t n=ftell(fp);rewind(fp);assert(n%sizeof(T)==0);
 vector<T>d(n/sizeof(T));size_t b=fread(d.data(),1,n,fp);assert(b==n);fclose(fp);return d;
}
