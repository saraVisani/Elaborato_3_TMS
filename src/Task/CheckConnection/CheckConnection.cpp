#include "CheckConnection.h"

void CheckConnection::tick() {
    Serial.println("[CheckConnection] Tick");

    if (!mqttService.isWifiConnected()) {
        Serial.println("[CheckConnection] Wi-Fi assente");
        mqttService.connectWiFi();

        if (!mqttService.isWifiConnected()) {
            ledOK->turnOff();
            ledAlarm->turnOn();
            State::setSystemState(ProblemState::UNCONNECTED);
            return;
        }
    }

    if (!mqttService.isConnected()) {
        Serial.println("[CheckConnection] Connessione MQTT...");
        bool connected = mqttService.connectMQTT();

        Serial.print("[CheckConnection] MQTT: ");
        Serial.println(connected ? "connesso" : "non connesso");
    }

    mqttService.loop();

    if (mqttService.isConnected()) {
        ledOK->turnOn();
        ledAlarm->turnOff();
        State::setSystemState(ProblemState::SYSTEM_OK);
    } else {
        ledOK->turnOff();
        ledAlarm->turnOn();
        State::setSystemState(ProblemState::UNCONNECTED);
    }
}
