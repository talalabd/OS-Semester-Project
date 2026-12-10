#pragma once
#include "request.hpp"
#include <deque>
#include <mutex>
#include <vector>
class RequestQueue {
    std::deque<DiskRequest> queue_;
    mutable std::mutex mutex_;
public:
    void push(const DiskRequest& r) { std::lock_guard<std::mutex> lock(mutex_); queue_.push_back(r); }
    std::vector<DiskRequest> snapshot() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return {queue_.begin(), queue_.end()};
    }
    bool erase_id(int id) {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto it = queue_.begin(); it != queue_.end(); ++it)
            if (it->id == id) { queue_.erase(it); return true; }
        return false;
    }
    bool empty() const { std::lock_guard<std::mutex> lock(mutex_); return queue_.empty(); }
    std::size_t size() const { std::lock_guard<std::mutex> lock(mutex_); return queue_.size(); }
};
