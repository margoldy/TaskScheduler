#ifndef DEPENDENCY_MANAGER_H
#define DEPENDENCY_MANAGER_H

#include <vector>
#include "Task.h"

class DependencyManager {
public:
    bool canRun(Task* task, const std::vector<Task*>& allTasks);
    bool hasCycle(const std::vector<Task*>& tasks);
};

#endif