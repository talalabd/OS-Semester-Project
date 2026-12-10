#pragma once
#include <string>
enum class ProcessState { Ready, Running, Waiting, Completed };
inline std::string state_name(ProcessState s) {
    switch(s){case ProcessState::Ready:return "Ready";case ProcessState::Running:return "Running";
    case ProcessState::Waiting:return "Waiting";default:return "Completed";}
}
