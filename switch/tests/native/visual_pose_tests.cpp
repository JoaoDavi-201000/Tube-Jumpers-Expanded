#include "tj/visual_pose.hpp"
#include <cassert>
#include <cmath>
int main(){
 for(double dt:{1./60,1./30}){double acc=0,x=0,last=-1;for(int i=0;i<600;i++){acc+=dt;while(acc>=.02){x+=.02;acc-=.02;}auto p=tj::blendPose({x-.02,0,0},{x,0,0},acc/.02);assert(p.x>=last-1e-12);assert(std::abs(p.x-(x-.02+acc))<1e-12);last=p.x;}}
 auto a=tj::blendPose({0,0,3.13},{1,1,-3.13},.5);assert(std::abs(a.angle-std::acos(-1.))<.001);assert(a.x==.5);
 auto t=tj::blendPose({0,0,0},{10,0,0},.5);assert(t.x==10);
 assert(tj::blendPose({0,0,0},{1,0,0},-1).x==0);assert(tj::blendPose({0,0,0},{1,0,0},2).x==1);
 assert(tj::visualIdentity()!=tj::visualIdentity());
}
