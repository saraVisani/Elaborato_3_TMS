#include "InputOutput.h"

void InputOutput::tick() {
    const float level = State::getDistanceToGround();

    if (!mqttService.isConnected()) {
        return;
    }

    if (!mqttService.publishLevel(level)) {
        // Publication failed; CheckConnection will handle recovery.
        State::setSystemState(ProblemState::UNCONNECTED);
    }
}