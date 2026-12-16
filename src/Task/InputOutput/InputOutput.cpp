#include "InputOutput.h"

void InputOutput::tick() {
    static unsigned long lastPublishTime = 0;

    const unsigned long now = millis();

    if (lastPublishTime != 0) {
        Serial.print("[InputOutput] Intervallo tra publish: ");
        Serial.print(now - lastPublishTime);
        Serial.println(" ms");
    }

    lastPublishTime = now;

    const float level = State::getDistanceToGround();

    if (!mqttService.isConnected()) {
        State::setSystemState(ProblemState::UNCONNECTED);
        return;
    }

    if (!mqttService.publishLevel(level)) {
        State::setSystemState(ProblemState::UNCONNECTED);
    }
}