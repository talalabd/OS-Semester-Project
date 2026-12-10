#pragma once
#include <mutex>
#include <semaphore>
class ResourceSynchronization {
    std::mutex queue_mutex_;
    std::counting_semaphore<64> slots_{64};
public:
    std::mutex& queue_mutex() { return queue_mutex_; }
    void acquire_slot() { slots_.acquire(); }
    void release_slot() { slots_.release(); }
};
