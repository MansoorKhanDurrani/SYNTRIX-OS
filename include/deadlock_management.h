
#ifndef DEADLOCK_MANAGEMENT_H
#define DEADLOCK_MANAGEMENT_H

#include "common.h"
#include "dashboard.h"

// Banker's Algorithm
DeadlockResults bankersAlgorithm();
// GUI-compatible Banker's Algorithm
DeadlockResults bankersAlgorithm(
    const std::vector<std::vector<int>>& allocation,
    const std::vector<std::vector<int>>& maximum,
    const std::vector<int>& available
);
#endif
