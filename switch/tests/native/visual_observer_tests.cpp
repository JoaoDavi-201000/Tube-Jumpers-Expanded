#include "tj/game.hpp"
#include <cassert>
int main(int argc,char**argv){using namespace tj;Data d(argv[1]);auto base=std::filesystem::temp_directory_path()/"tj-visual-observer-test";Storage sa(base/"a"),sb(base/"b");
 for(auto mode:{"classic","oneBoat","fast"})for(int cadence=0;cadence<3;cadence++){Game a(d,sa,42),b(d,sb,42);a.testMode=b.testMode=true;a.chooseMode(mode);b.chooseMode(mode);a.chooseCount(4);b.chooseCount(4);a.start();b.start();for(int i=0;i<4;i++){a.ready(i);b.ready(i);}int captures=0;b.beforeVisualStep=[&]{for(auto&e:b.entities)if(!e->destroyed)for(auto&item:e->bodies){auto p=item.second->GetPosition();assert(std::isfinite(p.x));}captures++;};for(int i=0;i<240;i++){if(i==80){a.pause();b.pause();}if(i==85){a.resume();b.resume();}a.held[0]=b.held[0]=(i%7)<2;a.pressed[0]=b.pressed[0]=(i%7)==0;double dt=cadence==0?1./60:cadence==1?1./30:(i%5==0?.071:.009);a.frame(dt);b.frame(dt);assert(a.snapshot()==b.snapshot());assert(a.rng.state==b.rng.state);}assert(captures>0);}
 std::filesystem::remove_all(base);
}
