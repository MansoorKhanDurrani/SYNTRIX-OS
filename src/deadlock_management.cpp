
#include "../include/deadlock_management.h"

#include <iostream>
#include <vector>

using namespace std;

// Banker's Algorithm
DeadlockResults bankersAlgorithm() {

    DeadlockResults results;

    int processCount, resourceCount;

    cout << "\n========== BANKER'S ALGORITHM ==========\n";

    cout << "Enter number of processes: ";
    cin >> processCount;

    cout << "Enter number of resource types: ";
    cin >> resourceCount;

    if (processCount <= 0 || resourceCount <= 0) {
        cout << "\nInvalid input!\n";
        return results;
    }

    vector<vector<int>> allocation(
        processCount, vector<int>(resourceCount)
    );

    vector<vector<int>> maximum(
        processCount, vector<int>(resourceCount)
    );

    vector<vector<int>> need(
        processCount, vector<int>(resourceCount)
    );

    vector<int> available(resourceCount);

    // Input Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";

    for (int i = 0; i < processCount; i++) {
        cout << "P" << i << ": ";

        for (int j = 0; j < resourceCount; j++) {
            cin >> allocation[i][j];
        }
    }

    // Input Maximum Matrix
    cout << "\nEnter Maximum Matrix:\n";

    for (int i = 0; i < processCount; i++) {
        cout << "P" << i << ": ";

        for (int j = 0; j < resourceCount; j++) {
            cin >> maximum[i][j];
        }
    }

    // Input Available Resources
    cout << "\nEnter Available Resources:\n";

    for (int j = 0; j < resourceCount; j++) {
        cin >> available[j];
    }

    // Calculate Need Matrix
    for (int i = 0; i < processCount; i++) {
        for (int j = 0; j < resourceCount; j++) {

            if (maximum[i][j] < allocation[i][j]) {
                cout << "\nInvalid matrices: Maximum cannot be less than Allocation.\n";
                return results;
            }

            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    // Banker's Safety Algorithm
    vector<bool> finish(processCount, false);

    vector<int> safeSequence;

    vector<int> work = available;

    while (safeSequence.size() < processCount) {

        bool found = false;

        for (int i = 0; i < processCount; i++) {

            if (finish[i]) {
                continue;
            }

            bool canExecute = true;

            for (int j = 0; j < resourceCount; j++) {

                if (need[i][j] > work[j]) {
                    canExecute = false;
                    break;
                }
            }

            if (canExecute) {

                for (int j = 0; j < resourceCount; j++) {
                    work[j] += allocation[i][j];
                }

                safeSequence.push_back(i);
                finish[i] = true;
                found = true;
            }
        }

        if (!found) {
            break;
        }
    }

    // Display Need Matrix
    cout << "\nNeed Matrix:\n";

    for (int i = 0; i < processCount; i++) {

        cout << "P" << i << ": ";

        for (int j = 0; j < resourceCount; j++) {
            cout << need[i][j] << " ";
        }

        cout << "\n";
    }
    results.evaluated = true;

    // Store Results for Dashboard
    results.isSafe =
        safeSequence.size() == static_cast<size_t>(processCount);

    results.safeSequence = safeSequence;

    // Display Result
    if (results.isSafe) {

        cout << "\nSystem is in a SAFE state.\n";
        cout << "Safe Sequence: ";

        for (int i = 0; i < safeSequence.size(); i++) {

            cout << "P" << safeSequence[i];

            if (i != safeSequence.size() - 1) {
                cout << " -> ";
            }
        }

        cout << "\n";
    }
    else {
        cout << "\nSystem is in an UNSAFE state.\n";
        cout << "No safe sequence exists.\n";
    }

    cout << "========================================\n";

    return results;
}

// GUI-compatible Banker's Algorithm
DeadlockResults bankersAlgorithm(
    const vector<vector<int>>& allocation,
    const vector<vector<int>>& maximum,
    const vector<int>& available
) {

    DeadlockResults results;

    int processCount = static_cast<int>(allocation.size());

    if (processCount == 0 ||
        maximum.size() != allocation.size() ||
        available.empty()) {
        return results;
    }

    int resourceCount = static_cast<int>(available.size());

    // Validate matrix dimensions and values
    for (int i = 0; i < processCount; i++) {

        if (allocation[i].size() != available.size() ||
            maximum[i].size() != available.size()) {
            return results;
        }

        for (int j = 0; j < resourceCount; j++) {

            if (allocation[i][j] < 0 ||
                maximum[i][j] < allocation[i][j]) {
                return results;
            }
        }
    }

    for (int value : available) {
        if (value < 0) {
            return results;
        }
    }

    // Calculate Need Matrix
    vector<vector<int>> need(
        processCount,
        vector<int>(resourceCount)
    );

    for (int i = 0; i < processCount; i++) {
        for (int j = 0; j < resourceCount; j++) {
            need[i][j] =
                maximum[i][j] - allocation[i][j];
        }
    }

    // Banker's Safety Algorithm
    vector<bool> finish(processCount, false);
    vector<int> safeSequence;
    vector<int> work = available;

    while (safeSequence.size() <
           static_cast<size_t>(processCount)) {

        bool found = false;

        for (int i = 0; i < processCount; i++) {

            if (finish[i]) {
                continue;
            }

            bool canExecute = true;

            for (int j = 0; j < resourceCount; j++) {
                if (need[i][j] > work[j]) {
                    canExecute = false;
                    break;
                }
            }

            if (canExecute) {

                for (int j = 0; j < resourceCount; j++) {
                    work[j] += allocation[i][j];
                }

                safeSequence.push_back(i);
                finish[i] = true;
                found = true;
            }
        }

        if (!found) {
            break;
        }
    }

    // Store results
    results.evaluated = true;

    results.isSafe =
        safeSequence.size() ==
        static_cast<size_t>(processCount);

    results.safeSequence = safeSequence;

    return results;
}
