
#include "../include/cpu_scheduling.h"

#include <iostream>
#include <algorithm>
#include <iomanip>
#include <vector>

using namespace std;


// ==========================================
// GANTT CHART DATA STRUCTURE
// ==========================================

struct GanttEntry {
    string processID;
    int startTime;
    int endTime;
};


// ==========================================
// DISPLAY GANTT CHART
// ==========================================

void displayGanttChart(const vector<GanttEntry>& chart) {

    cout << "\n========== CPU GANTT CHART ==========\n\n";

    if (chart.empty()) {
        cout << "No execution data available.\n";
        return;
    }

    cout << chart[0].startTime;

    for (const GanttEntry& entry : chart) {
        cout << " | " << entry.processID
             << " | " << entry.endTime;
    }

    cout << "\n=====================================\n";
}


// ==========================================
// 1. FIRST COME, FIRST SERVED (FCFS)
// ==========================================

void firstComeFirstServe(const vector<Process>& processes) {

    if (processes.empty()) {
        cout << "\nNo processes available!\n";
        return;
    }

    vector<Process> sortedProcesses = processes;

    stable_sort(
        sortedProcesses.begin(),
        sortedProcesses.end(),
        [](const Process& a, const Process& b) {
            return a.arrivalTime < b.arrivalTime;
        }
    );

    int currentTime = 0;

    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;

    vector<GanttEntry> ganttChart;

    cout << "\n========== FCFS SCHEDULING ==========\n";

    cout << "\nProcess\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";

    for (const Process& p : sortedProcesses) {

        if (currentTime < p.arrivalTime) {
            currentTime = p.arrivalTime;
        }

        int startTime = currentTime;

        int completionTime = currentTime + p.burstTime;

        int turnaroundTime = completionTime - p.arrivalTime;

        int waitingTime = turnaroundTime - p.burstTime;

        ganttChart.push_back({
            p.processID,
            startTime,
            completionTime
        });

        cout << p.processID << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t"
             << completionTime << "\t\t"
             << turnaroundTime << "\t\t"
             << waitingTime << "\n";

        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;

        currentTime = completionTime;
    }

    displayGanttChart(ganttChart);

    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time: "
         << totalWaitingTime / sortedProcesses.size() << "\n";

    cout << "Average Turnaround Time: "
         << totalTurnaroundTime / sortedProcesses.size() << "\n";

    cout << "=====================================\n";
}


// ==========================================
// 2. ROUND ROBIN (RR)
// ==========================================

void roundRobin(const vector<Process>& processes, int timeQuantum) {

    if (processes.empty()) {
        cout << "\nNo processes available!\n";
        return;
    }

    if (timeQuantum <= 0) {
        cout << "\nTime Quantum must be greater than zero!\n";
        return;
    }

    int n = processes.size();

    vector<int> remainingTime(n);
    vector<int> completionTime(n, 0);
    vector<int> order(n);

    vector<GanttEntry> ganttChart;

    for (int i = 0; i < n; i++) {
        remainingTime[i] = processes[i].burstTime;
        order[i] = i;
    }

    stable_sort(
        order.begin(),
        order.end(),
        [&](int a, int b) {
            return processes[a].arrivalTime <
                   processes[b].arrivalTime;
        }
    );

    vector<int> readyQueue;

    int currentTime = 0;
    int nextProcess = 0;

    cout << "\n========== ROUND ROBIN SCHEDULING ==========\n";

    while (nextProcess < n || !readyQueue.empty()) {

        // Handle CPU idle time
        if (readyQueue.empty() &&
            nextProcess < n &&
            currentTime < processes[order[nextProcess]].arrivalTime) {

            currentTime = processes[order[nextProcess]].arrivalTime;
        }

        // Add arrived processes
        while (nextProcess < n &&
               processes[order[nextProcess]].arrivalTime <= currentTime) {

            readyQueue.push_back(order[nextProcess]);
            nextProcess++;
        }

        int index = readyQueue.front();
        readyQueue.erase(readyQueue.begin());

        int startTime = currentTime;

        int executionTime = min(
            timeQuantum,
            remainingTime[index]
        );

        currentTime += executionTime;

        remainingTime[index] -= executionTime;

        // Record CPU execution interval
        ganttChart.push_back({
            processes[index].processID,
            startTime,
            currentTime
        });

        // Add newly arrived processes
        while (nextProcess < n &&
               processes[order[nextProcess]].arrivalTime <= currentTime) {

            readyQueue.push_back(order[nextProcess]);
            nextProcess++;
        }

        if (remainingTime[index] > 0) {
            readyQueue.push_back(index);
        }
        else {
            completionTime[index] = currentTime;
        }
    }

    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;

    cout << "\nProcess\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";

    for (int i = 0; i < n; i++) {

        int turnaroundTime =
            completionTime[i] - processes[i].arrivalTime;

        int waitingTime =
            turnaroundTime - processes[i].burstTime;

        cout << processes[i].processID << "\t"
             << processes[i].arrivalTime << "\t"
             << processes[i].burstTime << "\t"
             << completionTime[i] << "\t\t"
             << turnaroundTime << "\t\t"
             << waitingTime << "\n";

        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;
    }

    displayGanttChart(ganttChart);

    cout << fixed << setprecision(2);

    cout << "\nTime Quantum: " << timeQuantum;

    cout << "\nAverage Waiting Time: "
         << totalWaitingTime / n << "\n";

    cout << "Average Turnaround Time: "
         << totalTurnaroundTime / n << "\n";

    cout << "============================================\n";
}
