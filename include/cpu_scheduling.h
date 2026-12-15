
#ifndef CPU_SCHEDULING_H
#define CPU_SCHEDULING_H

#include "common.h"
#include "dashboard.h"

// CPU Scheduling Algorithms

CPUResults firstComeFirstServe(
    const std::vector<Process>& processes
);

CPUResults roundRobin(
    const std::vector<Process>& processes,
    int timeQuantum
);

#endif
