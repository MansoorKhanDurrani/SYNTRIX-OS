
#ifndef MEMORY_MANAGEMENT_H
#define MEMORY_MANAGEMENT_H

#include "common.h"
#include "dashboard.h"

// First Fit Memory Allocation
MemoryResults firstFitMemoryAllocation(
    const std::vector<Process>& processes
);
// GUI-compatible First Fit Memory Allocation
MemoryResults firstFitMemoryAllocation(
    const std::vector<Process>& processes,
    const std::vector<int>& memoryBlocks
);
#endif
