
#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "common.h"
#include <vector>
#include <string>

// Gantt Chart Segment
struct GanttEntry {
    std::string processID;
    int startTime;
    int endTime;
};

// CPU Scheduling Results
struct CPUResults {
    bool evaluated = false;
    std::string algorithmName;

    double averageWaitingTime = 0.0;
    double averageTurnaroundTime = 0.0;
    double cpuUtilization = 0.0;

    std::vector<GanttEntry> ganttChart;
};

// Memory Management Results
// Individual Memory Allocation Details
struct MemoryAllocationEntry {
    std::string processID;
    int requiredMemory;
    int allocatedBlock;
    int remainingMemory;
    bool allocated;
};

// Memory Management Results
struct MemoryResults {
    bool evaluated = false;

    int totalMemory = 0;
    int allocatedMemory = 0;
    int freeMemory = 0;

    int allocatedProcesses = 0;
    int unallocatedProcesses = 0;

    std::vector<MemoryAllocationEntry> allocationDetails;
    std::vector<int> remainingBlocks;
};
// Deadlock Management Results
struct DeadlockResults {
    bool evaluated = false;
    bool isSafe = false;
    std::vector<int> safeSequence;
};

// Combined Dashboard Data
struct DashboardData {
    int totalProcesses = 0;

    CPUResults cpu;
    MemoryResults memory;
    DeadlockResults deadlock;
};
// Dashboard Functions

DashboardData buildDashboardData(
    int totalProcesses,
    const CPUResults& cpu,
    const MemoryResults& memory,
    const DeadlockResults& deadlock
);

void displayDashboardSummary(
    const DashboardData& dashboard
);

#endif
