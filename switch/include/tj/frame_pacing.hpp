#pragma once
namespace tj {
// Tick units; preserve absolute phase across ordinary jitter, rebase only after
// a missed entire refresh. Does not change simulation time or discard dt.
inline double nextFrameDeadline(double previous,double now,double period){
 double next=previous+period;
 return now-next>period?now:next;
}
}
