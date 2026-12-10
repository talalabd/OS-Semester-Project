#pragma once
#include "../abdul_rehman/request.hpp"
#include <algorithm>
#include <vector>
inline int effective_priority(const DiskRequest& r, double now, double aging_rate = 0.1) {
    int improvement = static_cast<int>(std::max(0.0, now - r.enqueue_time) * aging_rate);
    return std::max(0, r.priority - improvement);
}
inline bool is_starving(const DiskRequest& r, double now, double threshold) {
    return now - r.enqueue_time >= threshold;
}
inline std::vector<DiskRequest> apply_aging(std::vector<DiskRequest> q, double now) {
    std::stable_sort(q.begin(), q.end(), [now](auto a, auto b) {
        int pa=effective_priority(a,now), pb=effective_priority(b,now);
        if (pa != pb) return pa < pb;
        return a.arrival_time < b.arrival_time;
    }); return q;
}
