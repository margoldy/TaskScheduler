#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include "Task.h"
#include "DependencyManager.h"
#include "Logger.h"
using namespace std;

class Scheduler {
private:
    static Scheduler* instance;
    vector<Task*> tasks;
    DependencyManager depManager;
    Logger* logger;
    
    Scheduler();

public:
    static Scheduler* getInstance();
    
    void addTask(Task* task);
    void checkSchedule(int64_t currentMinutes);
    void runReadyTasks();
    void listTasks() const;
    bool areAllTasksFinished() const;

    void saveToFile(const string& filename);
    void loadFromFile(const string& filename);
    bool removeTask(int id);
    void clearAllTasks();

    const vector<Task*>& getTasks() const { return tasks; }
    int getNextId() const;

    ~Scheduler();
};

#endif