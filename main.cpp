
#include <iostream>
#include <vector>

#include "include/common.h"
#include "include/cpu_scheduling.h"
#include "include/memory_management.h"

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
    cout << "6. Exit\n";

    cout << "============================================\n";
}

// CPU Scheduling submenu
void cpuSchedulingMenu(const vector<Process>& processes) {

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
                firstComeFirstServe(processes);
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

                roundRobin(processes, timeQuantum);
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
                    cpuSchedulingMenu(processes);
                }

                break;

            case 4:

    if (processes.empty()) {
        cout << "\nPlease register processes first!\n";
    }
    else {
        firstFitMemoryAllocation(processes);
    }

    break;

            case 5:
                cout << "\nDeadlock Management Module "
                     << "will be implemented later.\n";
                break;

            case 6:
                cout << "\nExiting application. Goodbye!\n";
                break;

            default:
                cout << "\nInvalid choice! Select 1-6.\n";
        }

    } while (choice != 6);

    return 0;
}
