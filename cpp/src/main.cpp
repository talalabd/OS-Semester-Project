#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <thread>
#include <chrono>
#include "../../team_work/abdul_rehman/request.hpp"
#include "../../team_work/abdul_rehman/request_queue.hpp"
#include "../../team_work/abdul_rehman/fcfs.hpp"
#include "../../team_work/abdul_rehman/sstf.hpp"
#include "../../team_work/talal_abdullah/scan.hpp"
#include "../../team_work/talal_abdullah/cscan.hpp"
#include "../../team_work/talal_abdullah/priority_edf_hybrid.hpp"
#include "../../team_work/talal_abdullah/interrupt_handler.hpp"
#include "../../team_work/muhammad_bin_riaz/starvation_prevention.hpp"
#include "../../team_work/muhammad_bin_riaz/buffer_cache.hpp"
#include "../../team_work/muhammad_bin_riaz/process_states.hpp"
#include "../../team_work/muhammad_bin_riaz/performance.hpp"

static std::vector<std::string> split(const std::string& s, char d) {
    std::vector<std::string> v; std::stringstream ss(s); std::string x;
    while(std::getline(ss,x,d)) v.push_back(x); return v;
}
int main() {
    std::string line;
    if(!std::getline(std::cin,line)){ std::cerr<<"Missing RUN header\n"; return 2; }
    auto h=split(line,'|');
    if(h.size()<6 || h[0]!="RUN"){ std::cerr<<"Invalid RUN header\n"; return 2; }
    std::string algorithm=h[1];
    int head=std::stoi(h[2]), cylinders=std::stoi(h[3]), cache_capacity=std::stoi(h[5]);
    double aging_threshold=std::stod(h[4]);
    RequestQueue queue;
    while(std::getline(std::cin,line)) {
        if(line.empty()) continue;
        auto p=split(line,'|'); if(p.size()<8 || p[0]!="REQ") continue;
        DiskRequest r;
        r.id=std::stoi(p[1]); r.process_id=std::stoi(p[2]); r.cylinder=std::stoi(p[3]);
        r.arrival_time=std::stod(p[4]); r.priority=std::stoi(p[5]); r.deadline=std::stod(p[6]);
        r.operation=p[7]; r.enqueue_time=r.arrival_time;
        if(r.cylinder>=0 && r.cylinder<cylinders) queue.push(r);
    }
    auto pending=queue.snapshot();
    std::vector<DiskRequest> ordered;
    if(algorithm=="FCFS") ordered=schedule_fcfs(pending,head);
    else if(algorithm=="SSTF") ordered=schedule_sstf(pending,head);
    else if(algorithm=="SCAN") ordered=schedule_scan(pending,head);
    else if(algorithm=="C-SCAN") ordered=schedule_cscan(pending,head);
    else if(algorithm=="Priority") ordered=schedule_priority(pending,head);
    else if(algorithm=="EDF") ordered=schedule_edf(pending,head);
    else if(algorithm=="Hybrid") ordered=schedule_hybrid(pending,head);
    else { std::cerr<<"Unknown algorithm: "<<algorithm<<"\n"; return 3; }

    BufferCache cache(static_cast<std::size_t>(std::max(0,cache_capacity)));
    InterruptHandler interrupts;
    PerformanceSummary metrics;
    double clock=0.0;
    for(const auto& r: ordered) {
        clock=std::max(clock,r.arrival_time);
        ProcessState state=ProcessState::Ready;
        state=ProcessState::Running;
        int seek=std::abs(r.cylinder-head);
        std::string key=std::to_string(r.process_id)+":"+std::to_string(r.cylinder);
        bool hit=(r.operation=="READ" && cache.get(key));
        if(r.operation=="READ" && !hit) cache.put(key);
        if(r.operation=="READ") ++metrics.cache_requests;
        if(hit) ++metrics.cache_hits;
        state=ProcessState::Waiting;
        double service=hit ? 0.05 : std::max(0.05, seek*0.01);
        double start=clock;
        clock += service;
        head=r.cylinder;
        state=ProcessState::Completed;
        interrupts.signal(r.id);
        double wait=std::max(0.0,start-r.arrival_time);
        double turnaround=clock-r.arrival_time;
        ++metrics.completed; metrics.total_seek+=seek; metrics.total_wait+=wait;
        metrics.total_turnaround+=turnaround;
        if(clock>r.deadline) ++metrics.deadline_misses;
        std::cout<<"ROW|"<<r.id<<"|"<<r.process_id<<"|"<<r.cylinder<<"|"<<start<<"|"<<clock<<"|"<<wait<<"|"<<seek<<"|"<<(hit?1:0)<<"|"<<state_name(state)<<"\n";
    }
    // Interrupt handler drains queued completion events on destruction.
    metrics.interrupts=static_cast<int>(ordered.size());
    metrics.finish_time=clock;
    std::cout<<"METRIC|"<<metrics.completed<<"|"<<metrics.total_seek<<"|"<<metrics.average_wait()
             <<"|"<<metrics.average_turnaround()<<"|"<<metrics.throughput()<<"|"<<metrics.deadline_misses
             <<"|"<<metrics.cache_hits<<"|"<<metrics.cache_requests<<"|"<<metrics.interrupts<<"\n";
    std::cout<<"END\n";
    return 0;
}
