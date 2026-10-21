#ifndef __INPUTOUTPUT__
#define __INPUTOUTPUT__

#include "Task/Task.h"

class InputOutput: public Task {
    public:
        void tick() override;
        bool guard() override {
            return State::matchSystemState(ProblemState::SYSTEM_OK);
        }
        inline TaskType getType() override {
            return T_INPUTOUTPUT;
        }
};

#endif