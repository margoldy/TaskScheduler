#ifndef SCHEDULE_STRATEGY_H
#define SCHEDULE_STRATEGY_H

#include <cstdint>

using namespace std;

class ScheduleStrategy {
public:
    virtual bool isTimeToRun(int64_t currentMinutes, int64_t scheduledMinutes) = 0;
    virtual ~ScheduleStrategy() {}
};

class SimpleScheduleStrategy : public ScheduleStrategy {
public:
    bool isTimeToRun(int64_t currentMinutes, int64_t scheduledMinutes) override {
        return currentMinutes >= scheduledMinutes;
    }
};

#endif