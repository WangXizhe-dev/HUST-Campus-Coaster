#pragma once
// Tangent plane for riders on the rising east ramp. Same projection in collision and animation.
inline float roadGrade(float x,float y,int k){
 if(k!=3||x<1166||x>1256||y<858||y>881)return 0;
 static vector<pair<float,float>> slope=[](){
  ifstream f("slope.txt");int n;float x,y,z,w;f>>n;vector<pair<float,float>>s;
  while(f>>x>>y>>z>>w)s.emplace_back(x,z);
  return s;
 }();
 auto z=[&](float v){auto i=lower_bound(slope.begin(),slope.end(),pair<float,float>(v,-100));auto j=i-1;return j->second+(i->second-j->second)*(v-j->first)/(i->first-j->first);};
 return (z(x+3.53)-z(x-3.53))/7.06f;
}
