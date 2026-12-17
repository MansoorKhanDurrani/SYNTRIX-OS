
#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Common structure for all processes

// Process lifecycle states
enum class ProcessState {
    New,
    Ready,
    Running,
    Waiting,
    Terminated
};

// Common structure for all processes
struct Process {
    string processID;
    int arrivalTime;
    int burstTime;
    int priority;
    int memoryRequired;

    // Process lifecycle information
    ProcessState state = ProcessState::New;
    int remainingTime = 0;
    bool suspended = false;
};


// Display registered processes
inline void displayProcesses(const vector<Process>& processes) {

    cout << "\n========== PROCESS DETAILS ==========\n";
    cout << "Process ID\tArrival\tBurst\tPriority\tMemory\n";

    for (const Process& p : processes) {
        cout << p.processID << "\t\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t"
             << p.priority << "\t\t"
             << p.memoryRequired << " MB\n";
    }

    cout << "=====================================\n";
}

#endif
