#pragma once
#include <string>
struct DiskRequest {
    int id{};
    int process_id{};
    int cylinder{};
    double arrival_time{};
    int priority{};       // lower number = higher priority
    double deadline{1e9};
    std::string operation{"READ"};
    double enqueue_time{};
};
