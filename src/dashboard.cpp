
#include "../include/dashboard.h"

#include <iostream>
#include <iomanip>

using namespace std;


// ==========================================
// BUILD COMBINED DASHBOARD DATA
// ==========================================

DashboardData buildDashboardData(
    int totalProcesses,
    const CPUResults& cpu,
    const MemoryResults& memory,
    const DeadlockResults& deadlock
) {

    DashboardData dashboard;

    dashboard.totalProcesses = totalProcesses;

    dashboard.cpu = cpu;
    dashboard.memory = memory;
    dashboard.deadlock = deadlock;

    return dashboard;
}


// ==========================================
// DISPLAY DASHBOARD SUMMARY
// ==========================================

void displayDashboardSummary(
    const DashboardData& dashboard
) {

    cout << "\n";
    cout << "==================================================\n";
    cout << "             SYSTEM RESULTS DASHBOARD             \n";
    cout << "==================================================\n";

    // General Statistics
    cout << "\n========== GENERAL OVERVIEW ==========\n";

    cout << "Total Processes: "
         << dashboard.totalProcesses << "\n";


    // CPU Scheduling Statistics
        // CPU Performance
    cout << "\n========== CPU PERFORMANCE ==========\n";

    if (!dashboard.cpu.evaluated) {
        cout << "Status: NOT RUN\n";
    } else {
        cout << "Algorithm: " << dashboard.cpu.algorithmName << "\n";
        cout << "Average Waiting Time: "
             << dashboard.cpu.averageWaitingTime << "\n";
        cout << "Average Turnaround Time: "
             << dashboard.cpu.averageTurnaroundTime << "\n";
        cout << "CPU Utilization: "
             << dashboard.cpu.cpuUtilization << "%\n";
        cout << "Gantt Chart Segments: "
             << dashboard.cpu.ganttChart.size() << "\n";
    }


    // Memory Statistics
       // Memory Performance
    cout << "\n========== MEMORY PERFORMANCE ==========\n";

    if (!dashboard.memory.evaluated) {
        cout << "Status: NOT RUN\n";
    } else {
        cout << "Total Memory: "
             << dashboard.memory.totalMemory << " MB\n";
        cout << "Allocated Memory: "
             << dashboard.memory.allocatedMemory << " MB\n";
        cout << "Free Memory: "
             << dashboard.memory.freeMemory << " MB\n";
        cout << "Allocated Processes: "
             << dashboard.memory.allocatedProcesses << "\n";
        cout << "Unallocated Processes: "
             << dashboard.memory.unallocatedProcesses << "\n";
    }


    // Deadlock Statistics
    // Deadlock Statistics
cout << "\n========== DEADLOCK STATUS ==========\n";

if (!dashboard.deadlock.evaluated) {

    cout << "System Status: NOT RUN\n";
}

else if (dashboard.deadlock.isSafe) {

    cout << "System Status: SAFE\n";

    cout << "Safe Sequence: ";

    for (size_t i = 0;
         i < dashboard.deadlock.safeSequence.size();
         i++) {

        cout << "P" << dashboard.deadlock.safeSequence[i];

        if (i + 1 < dashboard.deadlock.safeSequence.size()) {
            cout << " -> ";
        }
    }

    cout << "\n";
}

else {

    cout << "System Status: UNSAFE\n";
    cout << "No safe sequence available.\n";
}
    cout << "\n==================================================\n";
    cout << "              END OF DASHBOARD                   \n";
    cout << "==================================================\n";
}
