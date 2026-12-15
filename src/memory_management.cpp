
#include "../include/memory_management.h"

#include <iostream>
#include <vector>

using namespace std;

// First Fit Memory Allocation
MemoryResults firstFitMemoryAllocation(
    const vector<Process>& processes
) {

    MemoryResults results;

    if (processes.empty()) {
        cout << "\nNo processes available!\n";
        return results;
    }

    int blockCount;

    cout << "\nEnter number of memory blocks: ";

    if (!(cin >> blockCount) || blockCount <= 0) {
        cout << "\nInvalid number of memory blocks!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return results;
    }

    vector<int> memoryBlocks(blockCount);

    // Input memory block sizes
    for (int i = 0; i < blockCount; i++) {

        cout << "Enter size of Block B" << i + 1 << " (MB): ";

        if (!(cin >> memoryBlocks[i]) || memoryBlocks[i] <= 0) {
            cout << "\nInvalid memory block size!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return results;
        }
    }

    // Calculate total memory before allocation
    for (int block : memoryBlocks) {
        results.totalMemory += block;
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

                results.allocatedMemory += processes[i].memoryRequired;
                results.allocatedProcesses++;

                break;
            }
        }
    }

    results.unallocatedProcesses =
        static_cast<int>(processes.size()) -
        results.allocatedProcesses;

    // Calculate remaining free memory
    for (int block : memoryBlocks) {
        results.freeMemory += block;
    }

    // Display allocation results
    cout << "\n========== FIRST FIT MEMORY ALLOCATION ==========\n";

    cout << "\nProcess\tRequired\tAllocated Block\tRemaining Memory\n";

    for (int i = 0; i < processes.size(); i++) {

        cout << processes[i].processID << "\t"
             << processes[i].memoryRequired << " MB\t";

        if (allocation[i] != -1) {

            int block = allocation[i];

            cout << "B" << block + 1 << "\t\t"
                 << remainingAfterAllocation[i] << " MB\n";
        }
        else {

            cout << "Not Allocated\t-\n";
        }
    }

    cout << "\nAllocated Processes: "
         << results.allocatedProcesses << "/" << processes.size();

    cout << "\nUnallocated Processes: "
         << results.unallocatedProcesses;

    cout << "\n\nTotal Memory: "
         << results.totalMemory << " MB";

    cout << "\nAllocated Memory: "
         << results.allocatedMemory << " MB";

    cout << "\nFree Memory: "
         << results.freeMemory << " MB";

    cout << "\n\nRemaining Memory in Blocks:\n";

    for (int i = 0; i < blockCount; i++) {

        cout << "B" << i + 1 << ": "
             << memoryBlocks[i] << " MB\n";
    }

    cout << "=================================================\n";
    results.evaluated = true;

    return results;
}
