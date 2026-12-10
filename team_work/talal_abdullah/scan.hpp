#pragma once
#include "../abdul_rehman/request.hpp"
#include <algorithm>
#include <vector>
inline std::vector<DiskRequest> schedule_scan(std::vector<DiskRequest> q, int head) {
    std::vector<DiskRequest> up, down;
    for (auto r : q) (r.cylinder >= head ? up : down).push_back(r);
    std::sort(up.begin(), up.end(), [](auto a, auto b){ return a.cylinder < b.cylinder; });
    std::sort(down.begin(), down.end(), [](auto a, auto b){ return a.cylinder > b.cylinder; });
    up.insert(up.end(), down.begin(), down.end()); return up;
}
