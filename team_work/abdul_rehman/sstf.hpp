#pragma once
#include "request.hpp"
#include <algorithm>
#include <cstdlib>
#include <vector>
inline std::vector<DiskRequest> schedule_sstf(std::vector<DiskRequest> q, int head) {
    std::vector<DiskRequest> out;
    while (!q.empty()) {
        auto it = std::min_element(q.begin(), q.end(), [head](const auto& a, const auto& b) {
            int da = std::abs(a.cylinder - head), db = std::abs(b.cylinder - head);
            if (da != db) return da < db;
            if (a.arrival_time != b.arrival_time) return a.arrival_time < b.arrival_time;
            return a.id < b.id;
        });
        head = it->cylinder; out.push_back(*it); q.erase(it);
    }
    return out;
}
