#ifndef __MEASURELEVEL__
#define __MEASURELEVEL__

#include "Task/Task.h"

class MeasureLevel: public Task{
    private:
    float measure = 0.0f;
    public:
    void tick() override;
    bool guard() override {
        return State::matchSystemState(ProblemState::SYSTEM_OK);
    }
    inline TaskType getType() override {
        return TaskType::T_MEASURELEVEL;
    };
};

#endif