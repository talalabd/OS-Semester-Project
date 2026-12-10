#pragma once
#include "request.hpp"
#include <algorithm>
#include <vector>
inline std::vector<DiskRequest> schedule_fcfs(std::vector<DiskRequest> q, int) {
    std::stable_sort(q.begin(), q.end(), [](const auto& a, const auto& b) {
        if (a.arrival_time != b.arrival_time) return a.arrival_time < b.arrival_time;
        return a.id < b.id;
    });
    return q;
} // First Come First Serve (FCFS) scheduling algorithm
