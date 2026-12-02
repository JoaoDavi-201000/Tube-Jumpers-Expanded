#include "tj/frame_pacing.hpp"
#include <cassert>
#include <cmath>
int main(){double d=0,p=1000./60.;for(int i=1;i<=3600;i++){double now=(i-1)*p+((i%3)*2);d=tj::nextFrameDeadline(d,now,p);assert(std::abs(d-i*p)<1e-6);}assert(tj::nextFrameDeadline(100,200,10)==200);assert(tj::nextFrameDeadline(100,105,10)==110);assert(tj::nextFrameDeadline(100,119,10)==110);}
