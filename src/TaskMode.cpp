#include <iostream>
#include <sstream>
#include <ctime>
#include <algorithm>

#include "TaskMode.h"
#include "Scheduler.h"
#include "Command.h"
#include "TaskFactory.h"

using namespace std;

static void printHelp() {
    cout << "== Доступные команды ==" << endl;
    cout << "add <name> external <command> <time> [depends <ids>] - добавление задачи" << endl;
    cout << "   Пример: add backup external \"echo Backup\" 14:30" << endl;
    cout << "   Пример: add report external \"echo Report\" 14:35 depends 1" << endl;
    cout << "list - показать задачи" << endl;
    cout << "run - проверить и запустить" << endl;
    cout << "force <id> - принудительно запустить задачу" << endl;
    cout << "remove <id> - удалить задачу" << endl;
    cout << "clear - удалить все" << endl;
    cout << "help - справка" << endl;
    cout << "exit - выход" << endl;
}

static int getCurrentMinutes() {
    return time(nullptr) / 60;
}

static string minutesToTime(int64_t minutes) {
    int hours = minutes / 60;
    int mins = minutes % 60;
    char buffer[6];
    snprintf(buffer, sizeof(buffer), "%02d:%02d", hours, mins);
    return string(buffer);
}

static void processCommand(const string& cmdLine, Scheduler* sched) {
    stringstream ss(cmdLine);
    string cmd;
    ss >> cmd;
    
    if (cmd == "add") {
        string name, type;
        ss >> name >> type;

        if (type != "external") {
            cout << "Пока только external команды" << endl;
            return;
        }
        
        string command;
        char quote;
        ss >> quote; // ожидаем открывающую кавычку
        if (quote != '"') {
            cout << "Ошибка: команда должна быть в кавычках" << endl;
            return;
        }
        getline(ss, command, '"'); // все до закрывающей кавычки
        if (!command.empty() && command[0] == ' ') {
            command = command.substr(1);
        }
        
        // время
        string timeToken;
        string time;
        
        ss >> timeToken;
        string nextToken;

        if (ss >> nextToken) {
            if (nextToken.find(':') != string::npos) {
                //YYYY-MM-DD HH:MM
                time = timeToken + " " + nextToken;
            } else {
                // HH:MM
                time = timeToken;
                // nextToken обратно в поток
                stringstream temp;
                temp << nextToken;
                char c;
                while (temp >> c) ss.putback(c);
            }
        } else {
            // без depends
            time = timeToken;
        }
        
        string depKeyword;
        ss >> depKeyword;
        vector<int> deps;
        if (depKeyword == "depends") {
            int depId;
            while (ss >> depId) {
                deps.push_back(depId);
            }
        }        

        int nextId = sched->getNextId();

        // проверка на зависимость от себя же
        if (find(deps.begin(), deps.end(), nextId) != deps.end()) {
            cout << "Ошибка: задача не может зависеть от самой себя" << endl;
            return;
        }

        // зависимость от несуществующих
        bool hasInvalidDep = false;
        for (int depId : deps) {
            if (depId >= nextId) {
                cout << "Ошибка: задача " << depId << " ещё не существует" << endl;
                hasInvalidDep = true;
                break;
            }
        }
        if (hasInvalidDep) {
            return;
        }

        // все норм - создаем задачу
        SimpleTaskFactory factory;
        Task* task = factory.createTask(nextId, name, command, time);

        if (task->getSchedule() == "not set") {
            cout << "Ошибка: неверный формат времени. Задача не добавлена" << endl;
            delete task;
            return;
        }
        
        for (int depId : deps) {
            task->addDependency(depId);
        }
        sched->addTask(task);
        sched->saveToFile("tasks.txt");
        cout << "Задача '" << name << "' добавлена с id " << nextId << endl;
    }
    else if (cmd == "list") {
        sched->listTasks();
    }
    else if (cmd == "run") {
        int currentMinutes = getCurrentMinutes();
        cout << "Current time: " << minutesToTime(currentMinutes) << endl;
        sched->checkSchedule(currentMinutes);
        sched->runReadyTasks();
        sched->listTasks();
    }else if (cmd == "force") {
        int taskId;
        ss >> taskId;
        
        // задача по id
        Task* found = nullptr;
        for (Task* t : sched->getTasks()) {
            if (t->getId() == taskId) {
                found = t;
                break;
            }
        }
        if (!found) {
            cout << "Задача с id " << taskId << " не найдена" << endl;
            return;
        }
        
        // статус READY и запускаем
        found->setStatus(TaskStatus::READY);
        sched->runReadyTasks();
        sched->saveToFile("tasks.txt");
        cout << "Задача " << taskId << " принудительно запущена" << endl;
    }

    else if (cmd == "remove") {
        int taskId;
        ss >> taskId;
        if (sched->removeTask(taskId)) {
            sched->saveToFile("tasks.txt");
            cout << "Задача " << taskId << " удалена" << endl;
        } else {
            cout << "Задача не найдена" << endl;
        }
    }
    else if (cmd == "clear") {
        sched->clearAllTasks();
        sched->saveToFile("tasks.txt");
        cout << "Все задачи удалены" << endl;
    }
    else if (cmd == "help") {
        printHelp();
    }
    else if (cmd == "exit") {
        cout << "Завершено" << endl;
        exit(0);
    }
    else {
        cout << "Неизвестная команда. Введите help для подсказки" << endl;
    }
}

void taskMode() {
    cout << "\n== Управление задачами ==" << endl;
    printHelp();
    
    Scheduler* sched = Scheduler::getInstance();
    string line;
    
    while (true) {
        cout << "> ";
        getline(cin, line);
        if (line.empty()) continue;
        processCommand(line, sched);
    }
}