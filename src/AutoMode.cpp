#include "AutoMode.h"
#include "Scheduler.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <ctime>

using namespace std;

static int getCurrentMinutes() {
    /*time_t now = time(nullptr);
    tm* tm_now = localtime(&now);
    return tm_now->tm_hour * 60 + tm_now->tm_min;*/
    return time(nullptr) / 60;
}

static string minutesToTime(int minutes) {
    int hours = minutes / 60;
    int mins = minutes % 60;
    char buffer[6];
    snprintf(buffer, sizeof(buffer), "%02d:%02d", hours, mins);
    return string(buffer);
}

void autoMode() {
    cout << "=== Автоматический режим ===" << endl;
    cout << "Задачи из 'tasks.txt'. Ctrl+C для выхода\n" << endl;
    
    Scheduler* sched = Scheduler::getInstance();
    sched->loadFromFile("tasks.txt");
    sched->listTasks();
    
    int lastCheckedMinute = -1;
    
    while (true) {
        int currentMinutes = getCurrentMinutes();
        
        if (currentMinutes != lastCheckedMinute) {
            lastCheckedMinute = currentMinutes;
            cout << "\n--- Time: " << minutesToTime(currentMinutes) << " ---" << endl;
            sched->checkSchedule(currentMinutes);
            sched->runReadyTasks();
            sched->saveToFile("tasks.txt");
            sched->listTasks();
        }
        
        this_thread::sleep_for(chrono::seconds(30));
    }
}