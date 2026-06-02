#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>
#include <cstdint>
#include <optional>


#include "Command.h"
#include "Observer.h"
#include "ScheduleStrategy.h"
using namespace std;

enum class TaskStatus {
    WAITING,
    READY,
    RUNNING,
    DONE,
    ERROR
};

class Task {
    int id;
    string name;
    Command* command;
    string commandString;
    optional<int64_t> scheduledMinutes;
    TaskStatus status;
    vector<int> dependencies;
    vector<Observer*> observers;
    ScheduleStrategy* scheduleStrategy;

public:
    Task(int id, const string& name, 
        Command* cmd, const string& cmdString);
    virtual ~Task();

    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
    
    int getId() const;
    string getName() const;
    string getCommandString() const;
    TaskStatus getStatus() const;
    vector<int> getDependencies() const;
    string getSchedule() const;
    
    void setSchedule(const string& sched);
    void setStatus(TaskStatus newStatus);
    void addDependency(int taskId);

    //void setDevSchedule(int minutesFromNow);
    void setDevSchedule(time_t absoluteTime); 
    void setTaskData(int id, const string& name, 
        Command* cmd, const string& schedule, 
        const vector<int>& deps);
    
    bool isTimeToRun(int64_t currentMinutes) const;
    
    void attach(Observer* observer);
    void notifyObservers(int oldStatus);
    void setScheduleStrategy(ScheduleStrategy* strategy);
    int run();
};

#endif