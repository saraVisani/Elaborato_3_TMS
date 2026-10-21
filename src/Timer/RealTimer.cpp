#include "RealTimer.h"
#include <Arduino.h>

RealTimer::~RealTimer() {
    if (timerHandle != nullptr) {
        esp_timer_stop(timerHandle);
        esp_timer_delete(timerHandle);
        timerHandle = nullptr;
    }
}

void RealTimer::timerCallback(void* arg) {
    auto* timer = static_cast<RealTimer*>(arg);
    timer->timerFlag = true;
}

void RealTimer::setupPeriod(int periodMs) {
    if (periodMs <= 0) {
        return;
    }

    this->periodMs = periodMs;
    timerFlag = false;

    if (timerHandle != nullptr) {
        esp_timer_stop(timerHandle);
        esp_timer_delete(timerHandle);
        timerHandle = nullptr;
    }

    esp_timer_create_args_t timerArgs = {};
    timerArgs.callback = &RealTimer::timerCallback;
    timerArgs.arg = this;
    timerArgs.dispatch_method = ESP_TIMER_TASK;
    timerArgs.name = "scheduler_timer";

    ESP_ERROR_CHECK(esp_timer_create(&timerArgs, &timerHandle));

    // Periodic timer: period is expressed in microseconds.
    ESP_ERROR_CHECK(
        esp_timer_start_periodic(
            timerHandle,
            static_cast<uint64_t>(periodMs) * 1000ULL
        )
    );
}

void RealTimer::waitForNextTick() {
    while (!timerFlag) {
        delay(1);
    }

    timerFlag = false;
}