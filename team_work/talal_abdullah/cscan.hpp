#pragma once
#include "../abdul_rehman/request.hpp"
#include <algorithm>
#include <vector>
inline std::vector<DiskRequest> schedule_cscan(std::vector<DiskRequest> q, int head) {
    std::vector<DiskRequest> up, down;
    for (auto r : q) (r.cylinder >= head ? up : down).push_back(r);
    auto cmp=[](auto a, auto b){ return a.cylinder < b.cylinder; };
    std::sort(up.begin(), up.end(), cmp); std::sort(down.begin(), down.end(), cmp);
    up.insert(up.end(), down.begin(), down.end()); return up;
}
