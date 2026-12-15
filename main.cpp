
#include <iostream>
#include <vector>

#include "include/common.h"
#include "include/cpu_scheduling.h"
#include "include/memory_management.h"
#include "include/deadlock_management.h"
#include "include/dashboard.h"

using namespace std;

// Process input function
vector<Process> inputProcesses();

// Main application menu
void displayMenu() {

    cout << "\n";
    cout << "============================================\n";
    cout << "   SMART COMPUTER LAB RESOURCE MANAGER\n";
    cout << "============================================\n";

    cout << "1. Enter Process Information\n";
    cout << "2. Display Registered Processes\n";
    cout << "3. CPU Scheduling Module\n";
    cout << "4. Memory Management Module\n";
    cout << "5. Deadlock Management Module\n";
    cout << "6. Results Dashboard\n";
    cout << "7. Exit\n";

    cout << "============================================\n";
}

// CPU Scheduling submenu
void cpuSchedulingMenu(
    const vector<Process>& processes,
    CPUResults& cpuResults
) {

    int choice;

    do {
        cout << "\n========== CPU SCHEDULING ==========\n";
        cout << "1. First Come First Served (FCFS)\n";
        cout << "2. Round Robin (RR)\n";
        cout << "3. Back to Main Menu\n";
        cout << "===================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {

            case 1:
                cpuResults = firstComeFirstServe(processes);
                break;

            case 2: {
                int timeQuantum;

                cout << "\nEnter Time Quantum: ";

                if (!(cin >> timeQuantum) || timeQuantum <= 0) {
                    cout << "Invalid time quantum! Enter a positive integer.\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                cpuResults = roundRobin(processes, timeQuantum);
                break;
            }

            case 3:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice! Select 1-3.\n";
        }

    } while (choice != 3);
}

// Main function
int main() {

    vector<Process> processes;

    CPUResults cpuResults;
    MemoryResults memoryResults;
    DeadlockResults deadlockResults;

    bool cpuCompleted = false;
    bool memoryCompleted = false;
    bool deadlockCompleted = false;

    int choice = 0;

    do {

        displayMenu();

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {

            cout << "Invalid input! Enter a number.\n";

            cin.clear();
            cin.ignore(10000, '\n');

            continue;
        }

        switch (choice) {

                        case 1:
                processes = inputProcesses();

                cpuResults = CPUResults{};
                memoryResults = MemoryResults{};
                deadlockResults = DeadlockResults{};

                cpuCompleted = false;
                memoryCompleted = false;
                deadlockCompleted = false;
                break;

                break;

            case 2:

                if (processes.empty()) {
                    cout << "\nNo processes registered yet!\n";
                }
                else {
                    displayProcesses(processes);
                }

                break;

            case 3:

                if (processes.empty()) {
                    cout << "\nPlease register processes first!\n";
                }
                else {
                    cpuSchedulingMenu(processes, cpuResults);
                    cpuCompleted = cpuResults.evaluated;
                }

                break;

            case 4:

                if (processes.empty()) {
                    cout << "\nPlease register processes first!\n";
                }
                else {
                    memoryResults = firstFitMemoryAllocation(processes);
memoryCompleted = memoryResults.evaluated;
                }

                break;

            case 5:

               deadlockResults = bankersAlgorithm();
deadlockCompleted = deadlockResults.evaluated;

                break;

            case 6: {

                if (!cpuCompleted &&
                    !memoryCompleted &&
                    !deadlockCompleted) {

                    cout << "\nNo module results available yet!\n";
                    cout << "Run at least one module first.\n";
                    break;
                }

                DashboardData dashboard = buildDashboardData(
                    static_cast<int>(processes.size()),
                    cpuResults,
                    memoryResults,
                    deadlockResults
                );

                displayDashboardSummary(dashboard);

                break;
            }

            case 7:
                cout << "\nExiting application. Goodbye!\n";
                break;

            default:
                cout << "\nInvalid choice! Select 1-7.\n";
        }

    } while (choice != 7);

    return 0;
}
