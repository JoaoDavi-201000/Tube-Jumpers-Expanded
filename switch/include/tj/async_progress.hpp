#pragma once
#include "tj/core.hpp"
#include <condition_variable>
#include <mutex>
#include <optional>
#include <thread>
namespace tj {
// At most one immutable snapshot in flight and one newest snapshot pending.
// Acceptance is not a durable-save acknowledgement; flush waits for readback.
class AsyncProgress {
 std::mutex mutex;std::condition_variable wake;
 std::optional<Json> pending;bool busy=false,stopping=false,ok=true;
 std::function<bool(const Json&)> save;std::thread worker;
 void run(){std::unique_lock lock(mutex);for(;;){wake.wait(lock,[&]{return stopping||pending.has_value();});if(!pending&&stopping)break;Json value=std::move(*pending);pending.reset();busy=true;lock.unlock();bool success=false;try{success=save(value);}catch(...){success=false;}lock.lock();ok=success;busy=false;wake.notify_all();}}
public:
 explicit AsyncProgress(std::function<bool(const Json&)> fn):save(std::move(fn)),worker([this]{run();}){}
 void submit(const Json& value){std::lock_guard lock(mutex);pending=value;wake.notify_all();}
 bool flush(){std::unique_lock lock(mutex);wake.wait(lock,[&]{return !busy&&!pending;});return ok;}
 bool failed(){std::lock_guard lock(mutex);return !ok;}
 ~AsyncProgress(){flush();{std::lock_guard lock(mutex);stopping=true;wake.notify_all();}worker.join();}
 AsyncProgress(const AsyncProgress&)=delete;
};
}
