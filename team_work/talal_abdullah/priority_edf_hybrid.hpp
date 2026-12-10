#pragma once
#include "../abdul_rehman/request.hpp"
#include <algorithm>
#include <cmath>
#include <vector>
inline std::vector<DiskRequest> schedule_priority(std::vector<DiskRequest> q, int) {
    std::stable_sort(q.begin(), q.end(), [](auto a, auto b) {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.arrival_time < b.arrival_time;
    }); return q;
}
inline std::vector<DiskRequest> schedule_edf(std::vector<DiskRequest> q, int) {
    std::stable_sort(q.begin(), q.end(), [](auto a, auto b) {
        if (a.deadline != b.deadline) return a.deadline < b.deadline;
        return a.arrival_time < b.arrival_time;
    }); return q;
}
inline std::vector<DiskRequest> schedule_hybrid(std::vector<DiskRequest> q, int head) {
    if (q.empty()) return q;
    double earliest = q.front().deadline;
    for (auto r : q) earliest = std::min(earliest, r.deadline);
    std::vector<DiskRequest> urgent, normal;
    for (auto r : q) (r.deadline <= earliest + 5.0 ? urgent : normal).push_back(r);
    std::stable_sort(urgent.begin(), urgent.end(), [head](auto a, auto b) {
        if (a.deadline != b.deadline) return a.deadline < b.deadline;
        return std::abs(a.cylinder-head) < std::abs(b.cylinder-head);
    });
    auto rest = schedule_scan(normal, head);
    urgent.insert(urgent.end(), rest.begin(), rest.end()); return urgent;
}
