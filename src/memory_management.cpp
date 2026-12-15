
#include "../include/memory_management.h"

#include <iostream>
#include <vector>

using namespace std;

// First Fit Memory Allocation
void firstFitMemoryAllocation(
    const vector<Process>& processes
) {

    if (processes.empty()) {
        cout << "\nNo processes available!\n";
        return;
    }

    int blockCount;

    cout << "\nEnter number of memory blocks: ";

    if (!(cin >> blockCount) || blockCount <= 0) {
        cout << "\nInvalid number of memory blocks!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    vector<int> memoryBlocks(blockCount);

    // Input memory block sizes
    for (int i = 0; i < blockCount; i++) {

        cout << "Enter size of Block B" << i + 1 << " (MB): ";

        if (!(cin >> memoryBlocks[i]) || memoryBlocks[i] <= 0) {
            cout << "\nInvalid memory block size!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }
    }

    vector<int> allocation(processes.size(), -1);

    vector<int> remainingAfterAllocation(
        processes.size(), -1
    );

    // First Fit allocation logic
    for (int i = 0; i < processes.size(); i++) {

        for (int j = 0; j < blockCount; j++) {

            if (memoryBlocks[j] >= processes[i].memoryRequired) {

                allocation[i] = j;

                memoryBlocks[j] -= processes[i].memoryRequired;

                remainingAfterAllocation[i] = memoryBlocks[j];

                break;
            }
        }
    }

    // Display allocation results
    cout << "\n========== FIRST FIT MEMORY ALLOCATION ==========\n";

    cout << "\nProcess\tRequired\tAllocated Block\tRemaining Memory\n";

    int allocatedCount = 0;

    for (int i = 0; i < processes.size(); i++) {

        cout << processes[i].processID << "\t"
             << processes[i].memoryRequired << " MB\t";

        if (allocation[i] != -1) {

            int block = allocation[i];

            cout << "B" << block + 1 << "\t\t"
                 << remainingAfterAllocation[i] << " MB\n";

            allocatedCount++;
        }
        else {

            cout << "Not Allocated\t-\n";
        }
    }

    cout << "\nAllocated Processes: "
         << allocatedCount << "/" << processes.size();

    cout << "\nUnallocated Processes: "
         << processes.size() - allocatedCount;

    cout << "\n\nRemaining Memory in Blocks:\n";

    for (int i = 0; i < blockCount; i++) {

        cout << "B" << i + 1 << ": "
             << memoryBlocks[i] << " MB\n";
    }

    cout << "=================================================\n";
}
