#include "Task.h"
#include <iostream>
#include <ctime>
#include <sstream>
#include <iomanip>
using namespace std;

Task::Task(int id, const string& name, Command* cmd, const string& cmdString)
    : id(id), name(name), command(cmd), commandString(cmdString),
    status(TaskStatus::WAITING), scheduledMinutes(std::nullopt), 
    scheduleStrategy(new SimpleScheduleStrategy()) {}

Task::~Task() {
    delete command;
    delete scheduleStrategy;
}


void Task::setSchedule(const string& timeStr) {
    tm tm = {};
    istringstream ss(timeStr);

    // полная дата и время
    ss >> get_time(&tm, "%Y-%m-%d %H:%M");
    if (ss.fail()) {
        ss.clear();
        ss.str(timeStr);
        // только время
        ss >> get_time(&tm, "%H:%M");
        if (ss.fail()) {
            cerr << "Ошибка: неверный формат. Используйте YYYY-MM-DD HH:MM или HH:MM\n";
            scheduledMinutes = nullopt;
            return;
        }
        // добавляем сегодня
        time_t now = time(nullptr);
        std::tm* now_tm = localtime(&now); //текущая дата
        tm.tm_year = now_tm->tm_year;
        tm.tm_mon  = now_tm->tm_mon;
        tm.tm_mday = now_tm->tm_mday;
    }

    // проверка границ
    if (tm.tm_hour < 0 || tm.tm_hour > 23 || tm.tm_min < 0 || tm.tm_min > 59) {
        cerr << "Ошибка: неверное время. Введите верное значение от 00:00 до 23:59 включительно\n";
        scheduledMinutes = nullopt;
        return;
    }

    time_t t = mktime(&tm); // превращает в секунды с 1970 года
    if (t == -1) {
        cerr << "Ошибка: недопустимая дата (например, 30 февраля)\n";
        scheduledMinutes = nullopt;
    } else {
        scheduledMinutes = t / 60;   // минуты с эпохи
    }
}

/*
void Task::setSchedule(const string& timeStr) {

    cout << "=== DEBUG setSchedule ===" << endl;
    cout << "timeStr = '" << timeStr << "'" << endl;
    cout << "length = " << timeStr.length() << endl;
    cout << "hex chars: ";
    for (unsigned char c : timeStr) {
        cout << hex << (int)c << " ";
    }
    cout << dec << endl;

    
    vector<int> numbers;
    string currentNum;
    
    for (char c : timeStr) {
        if (isdigit(c)) {
            currentNum += c;
        } else if (!currentNum.empty()) {
            numbers.push_back(stoi(currentNum));
            currentNum.clear();
        }
    }
    if (!currentNum.empty()) {
        numbers.push_back(stoi(currentNum));
    }
    
    tm tm = {};
    time_t now = time(nullptr);
    std::tm* now_tm = localtime(&now);
    
    // Определяем формат по количеству цифр
    if (numbers.size() == 2) {
        // Только часы:минуты (например, 17:38)
        tm.tm_hour = numbers[0];
        tm.tm_min = numbers[1];
        tm.tm_sec = 0;
        tm.tm_year = now_tm->tm_year;
        tm.tm_mon = now_tm->tm_mon;
        tm.tm_mday = now_tm->tm_mday;
    } 
    else if (numbers.size() == 5) {
        // Полная дата (2026 06 01 17 38)
        tm.tm_year = numbers[0] - 1900;
        tm.tm_mon = numbers[1] - 1;
        tm.tm_mday = numbers[2];
        tm.tm_hour = numbers[3];
        tm.tm_min = numbers[4];
        tm.tm_sec = 0;
    } 
    else {
        cerr << "Ошибка: неверный формат. Используйте HH:MM или YYYY-MM-DD HH:MM\n";
        scheduledMinutes = nullopt;
        return;
    }

    if (tm.tm_hour < 0 || tm.tm_hour > 23 || tm.tm_min < 0 || tm.tm_min > 59) {
        cerr << "Ошибка: часы от 0 до 23, минуты от 0 до 59\n";
        scheduledMinutes = nullopt;
        return;
    }
    
    time_t t = mktime(&tm);
    if (t == -1) {
        cerr << "Ошибка: недопустимая дата\n";
        scheduledMinutes = nullopt;
    } else {
        scheduledMinutes = t / 60;
    }
}


void Task::setDevSchedule(int minutesFromNow) {
    // текущее время
    time_t now = time(nullptr);
    tm* now_tm = localtime(&now);
    
    // + нужное количество минут
    now_tm->tm_min += minutesFromNow;
    time_t targetTime = mktime(now_tm);
    
    if (targetTime == -1) {
        cerr << "Ошибка: не удалось вычислить время через " << minutesFromNow << " минут\n";
        scheduledMinutes = nullopt;
    } else {
        scheduledMinutes = targetTime / 60;  // минуты с эпохи
    }
}*/

void Task::setDevSchedule(time_t absoluteTime) {
    scheduledMinutes = absoluteTime / 60;
    
    // Отладочный вывод
    tm* tm = localtime(&absoluteTime);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", tm);
    cout << "[DEBUG] Task " << name << " scheduled at " << buffer << endl;
}

void Task::setTaskData(int newId, const string& newName, 
    Command* cmd, const string& schedule, 
    const vector<int>& deps) {
    id = newId;
    name = newName;
    if (command != nullptr) {
        delete command;
    }
    command = cmd;
    setSchedule(schedule);
    dependencies = deps;
    status = TaskStatus::WAITING;
}

string Task::getSchedule() const {
    if (!scheduledMinutes.has_value()) {
        return "not set";
    }
    time_t t = scheduledMinutes.value() * 60;
    tm tm = *std::localtime(&t);   

    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", &tm);
    return string(buffer);
}

bool Task::isTimeToRun(int64_t currentMinutes) const {
    if (!scheduledMinutes.has_value()) return false;
    if (scheduleStrategy) {
        return scheduleStrategy->isTimeToRun(currentMinutes, 
            scheduledMinutes.value());
    }
    return currentMinutes >= scheduledMinutes.value();
}

int Task::run() {
    if (!command) return -1;
    setStatus(TaskStatus::RUNNING);
    cout << "[Task] Запущено: " << name << endl;
    int result = command->execute();
    setStatus(result == 0 ? TaskStatus::DONE : TaskStatus::ERROR);
    return result;
}


void Task::attach(Observer* observer) {
    observers.push_back(observer);
}

void Task::notifyObservers(int oldStatus) {
    for (Observer* obs : observers) {
        obs->onTaskStatusChanged(this, oldStatus, static_cast<int>(status));
    }
}

void Task::setScheduleStrategy(ScheduleStrategy* strategy) {
    if (scheduleStrategy) delete scheduleStrategy;
    scheduleStrategy = strategy;
}


void Task::setStatus(TaskStatus newStatus) {
    int oldStatus = static_cast<int>(status);
    status = newStatus;
    notifyObservers(oldStatus);
}
void Task::addDependency(int taskId) { dependencies.push_back(taskId); }
int Task::getId() const { return id; }
string Task::getName() const { return name; }
string Task::getCommandString() const { return commandString; }
TaskStatus Task::getStatus() const { return status; }
vector<int> Task::getDependencies() const { return dependencies; }