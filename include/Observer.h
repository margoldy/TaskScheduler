#ifndef OBSERVER_H
#define OBSERVER_H

class Task;

class Observer {
public:
    virtual void onTaskStatusChanged(Task* task, int oldStatus, int newStatus) = 0;
    virtual ~Observer() {}
};

#endif