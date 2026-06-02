#include "DevMode.h"
#include "Scheduler.h"
#include "Command.h"
#include "Logger.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <ctime>

using namespace std;

void devMode() {
    cout << "\n== DEV режим (1 сек = 1 минута) ==" << endl;
    cout << "Ctrl+C для выхода\n" << endl;
    
    Scheduler* sched = Scheduler::getInstance();
    Logger* logger = Logger::getInstance();
    
    /*
    time_t now = time(nullptr);
    
    Command* backupCmd = new ExternalCommand("echo 'Running backup...'");
    Task* backup = new Task(1, "Backup", backupCmd, "echo 'Running backup...'");
    backup->setDevSchedule(now + (9 * 60));   // через 9 минут
    
    Command* reportCmd = new ExternalCommand("echo 'Generating report...'");
    Task* report = new Task(2, "Report", reportCmd, "echo 'Generating report...'");
    report->setDevSchedule(now + (5 * 60));   // через 5 минут
    report->addDependency(1);
    
    sched->addTask(backup);
    sched->addTask(report);
    sched->listTasks();*/


    time_t now = time(nullptr);
    tm* now_tm = localtime(&now);
    
    // Устанавливаем время 23:55 сегодня
    now_tm->tm_hour = 23;
    now_tm->tm_min = 55;
    now_tm->tm_sec = 0;
    time_t startTime = mktime(now_tm);
    
    cout << "Стартовое время: " << ctime(&startTime);
    
    // Создаём задачу на сегодня 23:57 (через 2 минуты от старта)
    Command* task1Cmd = new ExternalCommand("echo 'Task 1: Today 23:57'");
    Task* task1 = new Task(1, "Task1_Today_23:57", task1Cmd, "echo 'Task 1'");
    time_t t1 = startTime + (2 * 60);  // +2 минуты
    task1->setDevSchedule(t1);
    
    // Создаём задачу на завтра 00:02 (через 7 минут от старта)
    Command* task2Cmd = new ExternalCommand("echo 'Task 2: Tomorrow 00:02'");
    Task* task2 = new Task(2, "Task2_Tomorrow_00:02", task2Cmd, "echo 'Task 2'");
    time_t t2 = startTime + (7 * 60);  // +7 минут (переход через полночь)
    task2->setDevSchedule(t2);
    
    // Создаём задачу на завтра 00:05, зависит от task2
    Command* task3Cmd = new ExternalCommand("echo 'Task 3: Tomorrow 00:05 (depends on task2)'");
    Task* task3 = new Task(3, "Task3_Tomorrow_00:05", task3Cmd, "echo 'Task 3'");
    time_t t3 = startTime + (10 * 60);  // +10 минут
    task3->setDevSchedule(t3);
    task3->addDependency(2);
    
    sched->addTask(task1);
    sched->addTask(task2);
    sched->addTask(task3);
    
    sched->listTasks();

    
    int simulatedMinutes = 0;
    auto lastRealTime = chrono::steady_clock::now();
    
    while (true) {
        auto nowReal = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::seconds>(nowReal - lastRealTime).count();
        
        if (elapsed >= 1) {
            simulatedMinutes++;
            lastRealTime = nowReal;
            
            time_t simulatedTime = startTime  + (simulatedMinutes * 60);
            tm* simulatedTm = localtime(&simulatedTime);

            char timeBuffer[20];
            strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M", simulatedTm);
            
            cout << "\n--- Time: " << timeBuffer << " ---" << endl;
            logger->log("DEV режим, время: " + string(timeBuffer));
            
            sched->checkSchedule(simulatedTime / 60);
            sched->runReadyTasks();
            sched->listTasks();
            
            if (sched->areAllTasksFinished()) {
                logger->log("DEV режим: все задачи выполнены");
                break;
            }
        }
        
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}