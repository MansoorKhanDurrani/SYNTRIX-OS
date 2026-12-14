
#ifndef CPU_SCHEDULING_H
#define CPU_SCHEDULING_H

#include "common.h"

// CPU Scheduling Algorithms

void firstComeFirstServe(const std::vector<Process>& processes);

void roundRobin(const std::vector<Process>& processes, int timeQuantum);

#endif
