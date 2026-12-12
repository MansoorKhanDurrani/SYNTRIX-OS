
#include "../include/common.h"
#include <limits>

// Safely accept an integer
int getValidInteger(string message, int minimum) {

    int value;

    while (true) {

        cout << message;

        if (cin >> value && value >= minimum) {
            return value;
        }

        cout << "Invalid input! Enter an integer >= "
             << minimum << ".\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Accept process information
vector<Process> inputProcesses() {

    vector<Process> processes;

    int count = getValidInteger(
        "\nEnter number of processes: ", 1
    );

    for (int i = 0; i < count; i++) {

        Process p;

        p.processID = "P" + to_string(i + 1);

        cout << "\nEnter details for "
             << p.processID << "\n";

        p.arrivalTime = getValidInteger(
            "Arrival Time: ", 0
        );

        p.burstTime = getValidInteger(
            "Burst Time: ", 1
        );

        p.priority = getValidInteger(
            "Priority (1 = highest): ", 1
        );

        p.memoryRequired = getValidInteger(
            "Memory Required (MB): ", 1
        );

        processes.push_back(p);
    }

    cout << "\nProcesses successfully registered!\n";

    return processes;
}
