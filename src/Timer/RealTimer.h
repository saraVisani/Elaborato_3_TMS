#ifndef __REALTIMER__
#define __REALTIMER__

#include "Timer.h"
#include <esp_timer.h>

class RealTimer : public Timer {
private:
    esp_timer_handle_t timerHandle = nullptr;
    volatile bool timerFlag = false;
    int periodMs = 0;

    static void timerCallback(void* arg);

public:
    RealTimer() = default;
    ~RealTimer();

    void setupPeriod(int periodMs) override;
    void waitForNextTick() override;
};

#endif