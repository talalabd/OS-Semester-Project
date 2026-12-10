#pragma once
#include <thread>
#include <vector>
#include <functional>
// Small helper for concurrent request-producer tasks. Disk service itself is serialized.
class ProducerThreads {
    std::vector<std::thread> threads_;
public:
    template<class F> void launch(F fn) { threads_.emplace_back(std::move(fn)); }
    void join() { for (auto& t : threads_) if (t.joinable()) t.join(); threads_.clear(); }
    ~ProducerThreads() { join(); }
};
