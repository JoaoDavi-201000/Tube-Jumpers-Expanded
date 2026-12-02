#include "tj/async_progress.hpp"
#include <cassert>
#include <future>
int main(){using namespace tj;std::promise<void> entered,release;auto gate=release.get_future();Json saved;int calls=0;{AsyncProgress q([&](const Json&v){if(++calls==1){entered.set_value();gate.wait();}saved=v;return true;});Json value={{"counter",1}};q.submit(value);entered.get_future().wait();for(int i=2;i<=100;i++){value["counter"]=i;q.submit(value);}value["counter"]=999;release.set_value();assert(q.flush());assert(saved["counter"]==100);assert(calls==2);}AsyncProgress bad([](const Json&){return false;});bad.submit({{"v",1}});assert(!bad.flush());assert(bad.failed());}
