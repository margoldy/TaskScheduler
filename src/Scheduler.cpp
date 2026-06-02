#include "Scheduler.h"
#include <iostream>
#include <fstream> 
#include <sstream>
#include <algorithm>
using namespace std;

Scheduler* Scheduler::instance = nullptr;

// конструктор
Scheduler::Scheduler() {
    logger = Logger::getInstance();
    logger->log("Планировщик инициализирован");
}

// получение экземпляра
Scheduler* Scheduler::getInstance() {
    if (!instance) {
        instance = new Scheduler();
    }
    return instance;
}

// добавление задачи в вектор
void Scheduler::addTask(Task* task) {
    task->attach(logger); 
    tasks.push_back(task);

    if (depManager.hasCycle(tasks)) {
        logger->log("ОШИБКА: Добавление задачи " + task->getName() + 
                   " создаёт циклическую зависимость!");
        tasks.pop_back();
        delete task;
        return;
    }

    string scheduleInfo = task->getSchedule();
    logger->log("Задача добавлена: " + task->getName() 
    + " (запланирована на " + scheduleInfo + ")");
}

// проверка расписания
void Scheduler::checkSchedule(int64_t currentMinutes) {
    time_t currentSeconds = currentMinutes * 60;
    tm* currentTm = localtime(&currentSeconds);
    
    char timeBuffer[20];
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M", currentTm);;

    logger->log("Проверка расписания к " + string(timeBuffer));
    for (Task* task : tasks) {
        if (task->getStatus() == TaskStatus::WAITING && task->isTimeToRun(currentMinutes)) {
            task->setStatus(TaskStatus::READY);
            logger->log("Задача " + task->getName() + " готова к запуску");
        }
    }
}

// запуск готовых задач
void Scheduler::runReadyTasks() {
    if (depManager.hasCycle(tasks)) {
        logger->log("ОШИБКА: Найдена циклическая зависимость!");
        return;
    }
    
    bool changed = true;
    while (changed) {
        changed = false;
        for (Task* task : tasks) {
            if (task->getStatus() == TaskStatus::READY && depManager.canRun(task, tasks)) {
                changed = true;
                int result = task->run();
                if (result == 0) {
                    logger->log("Задача " + task->getName() + " выполнена успешно");
                } else {
                    logger->log("Задача " + task->getName() + " не завершена с ошибкой: " + to_string(result));
                }
            }
        }
    }
}

bool Scheduler::areAllTasksFinished() const {
    for (Task* task : tasks) {
        if (task->getStatus() != TaskStatus::DONE && 
            task->getStatus() != TaskStatus::ERROR) {
            return false;
        }
    }
    return true;
}


void Scheduler::listTasks() const {
    cout << "\n== Список задач ==" << endl;
    for (Task* task : tasks) {
        string statusStr;
        switch (task->getStatus()) {
            case TaskStatus::WAITING: 
                statusStr = "WAITING"; 
                break;
            case TaskStatus::READY:   
                statusStr = "READY"; 
                break;
            case TaskStatus::RUNNING: 
                statusStr = "RUNNING"; 
                break;
            case TaskStatus::DONE:    
                statusStr = "DONE"; 
                break;
            case TaskStatus::ERROR:   
                statusStr = "ERROR"; 
                break;
        }
        string schedule = task->getSchedule();
        cout << "Task " << task->getId() << ": " << task->getName()
                  << " [" << statusStr << "] (" << schedule << ")" << endl;
    }
    cout << "=== ===\n" << endl;
}

bool Scheduler::removeTask(int id) {
    for (Task* task : tasks) {
        vector<int> deps = task->getDependencies();
        if (find(deps.begin(), deps.end(), id) != deps.end()) {
            logger->log("Нельзя удалить задачу " + to_string(id) + 
                       ": от неё зависит задача " + to_string(task->getId()));
            return false;
        }
    }
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if ((*it)->getId() == id) {
            delete *it;
            tasks.erase(it);
            logger->log("Задача с id=" + to_string(id) + " удалена");
            return true;
        }
    }
    logger->log("Задача с id=" + to_string(id) + " не найдена");
    return false;
}


int Scheduler::getNextId() const {
    int maxId = 0;
    for (Task* task : tasks) {
        if (task->getId() > maxId) maxId = task->getId();
    }
    return maxId + 1;
}

void Scheduler::saveToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        logger->log("Не удалось сохранить в " + filename);
        return;
    }
    
    for (Task* task : tasks) {
        if (task->getStatus() == TaskStatus::WAITING) {
            file << task->getId() << "|"
                 << task->getName() << "|"
                 << task->getCommandString() << "|"
                 << task->getSchedule() << "|"
                 << (int)task->getStatus() << "|";

            
            vector<int> deps = task->getDependencies();
            for (size_t i = 0; i < deps.size(); i++) {
                file << deps[i];
                if (i < deps.size() - 1) file << ",";
            }
            file << endl;
        }
    }
    logger->log("Сохранено в " + filename);
}

void Scheduler::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        logger->log("Файл " + filename + " не найден, создан пустой список");
        return;
    }

    for (Task* task : tasks) delete task;
    tasks.clear();
    
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string idStr, name, commandStr, 
            schedule, statusStr, depsStr;
        
        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, commandStr, '|'); 
        getline(ss, schedule, '|');
        getline(ss, statusStr, '|');
        getline(ss, depsStr, '|');
        
        int id = stoi(idStr);
        int statusInt = stoi(statusStr);

        Command* cmd = new ExternalCommand(commandStr);
        Task* task = new Task(id, name, cmd, commandStr);
        task->setSchedule(schedule);

        task->setStatus(static_cast<TaskStatus>(statusInt));
        
        if (!depsStr.empty()) {
            stringstream depsStream(depsStr);
            string depId;
            while (getline(depsStream, depId, ',')) {
                task->addDependency(stoi(depId));
            }
        }
        
        tasks.push_back(task);
    }
    logger->log("Загружено " + to_string(tasks.size()) + " задач из " + filename);
}

/*
void Scheduler::removeCompletedTasks() {
    for (auto it = tasks.begin(); it != tasks.end();) {
        TaskStatus status = (*it)->getStatus();
        if (status == TaskStatus::DONE || status == TaskStatus::ERROR) {
            delete *it;
            it = tasks.erase(it);
        } else {
            ++it;
        }
    }
}*/

void Scheduler::clearAllTasks() {
    for (Task* task : tasks) {
        delete task;
    }
    tasks.clear();
    logger->log("Все задачи удалены");
}

Scheduler::~Scheduler() {
    for (Task* task : tasks) delete task;
}