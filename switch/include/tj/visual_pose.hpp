#pragma once
#include <algorithm>
#include <cmath>
namespace tj {
struct VisualPose { double x=0,y=0,angle=0; };
inline VisualPose blendPose(VisualPose old,VisualPose now,double alpha){
 alpha=std::clamp(alpha,0.,1.);
 if(std::hypot(now.x-old.x,now.y-old.y)>3.)return now; // teleport, never smear
 double angle=std::remainder(now.angle-old.angle,2*std::acos(-1.));
 return {old.x+(now.x-old.x)*alpha,old.y+(now.y-old.y)*alpha,old.angle+angle*alpha};
}
inline unsigned long long visualIdentity(){static unsigned long long id=0;return ++id;}
}
