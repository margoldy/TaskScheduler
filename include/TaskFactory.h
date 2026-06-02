#ifndef TASK_FACTORY_H
#define TASK_FACTORY_H

#include "Task.h"
#include "Command.h"
#include <string>

using namespace std;

class TaskFactory {
public:
    virtual Task* createTask(int id, const string& name, const string& command, const string& schedule) = 0;
    virtual ~TaskFactory() {}
};

class SimpleTaskFactory : public TaskFactory {
public:
    Task* createTask(int id, const string& name, const string& command, const string& schedule) override {
        Command* cmd = new ExternalCommand(command);
        Task* task = new Task(id, name, cmd, command);
        task->setSchedule(schedule);
        return task;
    }
};

#endif