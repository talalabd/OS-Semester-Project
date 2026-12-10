#pragma once
#include <vector>
struct ExecutionMetric { double wait=0, turnaround=0; int seek=0; };
struct PerformanceSummary {
    int completed=0, total_seek=0, deadline_misses=0, cache_hits=0, cache_requests=0, interrupts=0;
    double total_wait=0, total_turnaround=0, finish_time=0;
    double average_wait() const { return completed ? total_wait/completed : 0; }
    double average_turnaround() const { return completed ? total_turnaround/completed : 0; }
    double throughput() const { return finish_time > 0 ? completed/finish_time : 0; }
};
