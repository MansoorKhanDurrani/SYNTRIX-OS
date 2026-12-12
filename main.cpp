
#include <iostream>
#include <vector>

#include "include/common.h"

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
    cout << "6. Disk Scheduling Module\n";
    cout << "7. Exit\n";

    cout << "============================================\n";
}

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
                cout << "\nCPU Scheduling Module "
                     << "will be implemented in Stage 2.\n";
                break;

            case 4:
                cout << "\nMemory Management Module "
                     << "will be implemented later.\n";
                break;

            case 5:
                cout << "\nDeadlock Management Module "
                     << "will be implemented later.\n";
                break;

            case 6:
                cout << "\nDisk Scheduling Module "
                     << "will be implemented later.\n";
                break;

            case 7:
                cout << "\nExiting application. Goodbye!\n";
                break;

            default:
                cout << "\nInvalid choice! Select 1-7.\n";
        }

    } while (choice != 7);

    return 0;
}
