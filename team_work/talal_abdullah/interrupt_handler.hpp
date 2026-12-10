#pragma once
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>
class InterruptHandler {
    std::mutex m_; std::condition_variable cv_; std::queue<int> events_;
    bool stopping_ = false; std::thread worker_; std::atomic<int> handled_{0};
    void loop() {
        for (;;) {
            std::unique_lock<std::mutex> lock(m_);
            cv_.wait(lock, [&]{ return stopping_ || !events_.empty(); });
            if (stopping_ && events_.empty()) return;
            events_.pop(); ++handled_;
        }
    }
public:
    InterruptHandler() : worker_([this]{ loop(); }) {}
    ~InterruptHandler() {
        { std::lock_guard<std::mutex> lock(m_); stopping_ = true; }
        cv_.notify_all(); if (worker_.joinable()) worker_.join();
    }
    void signal(int request_id) {
        { std::lock_guard<std::mutex> lock(m_); events_.push(request_id); }
        cv_.notify_one();
    }
    int handled() const { return handled_.load(); }
};
