#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include "Observer.h"

class Task;

class Logger : public Observer {
private:
    static Logger* instance;
    Logger();
public:
    static Logger* getInstance();
    void log(const std::string& message);
    void onTaskStatusChanged(Task* task, 
        int oldStatus, int newStatus) override;
    ~Logger();
};

#endif