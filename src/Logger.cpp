#include <iostream>
#include <fstream>
#include <ctime>
#include "Logger.h"
#include "Task.h"
using namespace std;

Logger* Logger::instance = nullptr;

Logger::Logger() {}

Logger* Logger::getInstance() {
    if (!instance) {
        instance = new Logger();
    }
    return instance;
}

void Logger::log(const string& message) {
    time_t now = time(nullptr);
    string timeStr = ctime(&now);
    timeStr.pop_back(); // убираем \n
    
    ofstream file("scheduler.log", ios::app);
    if (file.is_open()) {
        file << "[" << timeStr << "] " << message << endl;
    }
    cout << "[LOG] " << message << endl;
}

Logger::~Logger() {
    delete instance;
}

void Logger::onTaskStatusChanged(Task* task, 
        int oldStatus, int newStatus) {
    string oldStr, newStr;
    
    switch (oldStatus) {
        case 0: 
            oldStr = "WAITING"; 
            break;
        case 1: 
            oldStr = "READY"; 
            break;
        case 2: 
            oldStr = "RUNNING"; 
            break;
        case 3: 
            oldStr = "DONE"; 
            break;
        case 4: 
            oldStr = "ERROR"; 
            break;
        default: 
        oldStr = "UNKNOWN";
    }
    
    switch (newStatus) {
        case 0: 
            newStr = "WAITING"; 
            break;
        case 1: 
            newStr = "READY"; 
            break;
        case 2: 
            newStr = "RUNNING"; 
            break;
        case 3: 
            newStr = "DONE"; 
            break;
        case 4: 
            newStr = "ERROR"; 
            break;
        default: 
            newStr = "UNKNOWN";
    }
    
    log("Статус изменён: " + task->getName() + 
            " из " + oldStr + " в " + newStr);
}