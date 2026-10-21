
#ifndef __MQTTSERVICE__
#define __MQTTSERVICE__

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

class MqttService {
private:
    WiFiClient wifiClient;
    PubSubClient mqttClient;

public:
    MqttService();

    bool connectWiFi();
    bool connectMQTT();
    bool isConnected();
    void loop();
    bool publishLevel(float level);
    void disconnect();
    bool isWifiConnected();
};

#endif
