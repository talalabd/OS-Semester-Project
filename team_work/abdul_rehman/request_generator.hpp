#pragma once
#include "request.hpp"
#include <vector>
#include <random>
inline std::vector<DiskRequest> generate_requests(int count, int cylinders, unsigned seed = 42) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> cylinder_dist(0, cylinders - 1);
    std::uniform_int_distribution<int> priority_dist(1, 5);
    std::vector<DiskRequest> out;
    for (int i = 0; i < count; ++i)
        out.push_back({i + 1, i % 8 + 1, cylinder_dist(rng), i * 0.1,
                       priority_dist(rng), 20.0 + i * 2.0, "READ", i * 0.1});
    return out;
}
