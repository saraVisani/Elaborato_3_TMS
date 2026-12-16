
#include "MqttService.h"

// Replace with your Wi-Fi credentials and the PC's LAN IP.
static const char* WIFI_SSID = "Angelus";
static const char* WIFI_PASSWORD = "angelus0660";

static const char* MQTT_BROKER = "192.168.48.119";
static const int MQTT_PORT = 1883;
static const char* MQTT_CLIENT_ID = "TMS-ESP32";
static const char* TOPIC_LEVEL = "tank/level";

MqttService::MqttService() : mqttClient(wifiClient) {
    wifiClient.setNoDelay(true);
    mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
}

bool MqttService::connectWiFi() {
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("[WiFi] Gia connesso");
        return true;
    }

    Serial.println("[WiFi] Connessione ad Angelus...");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    // Attesa massima di 10 secondi per il test
    unsigned long start = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - start < 10000) {
        delay(250);
        Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("[WiFi] Connesso!");
        Serial.print("[WiFi] IP ESP32: ");
        Serial.println(WiFi.localIP());
        Serial.print("[WiFi] Gateway: ");
        Serial.println(WiFi.gatewayIP());
        return true;
    }

    Serial.print("[WiFi] Connessione fallita. Stato: ");
    Serial.println(WiFi.status());
    return false;
}

bool MqttService::connectMQTT() {
    if (mqttClient.connected()) {
        return true;
    }

    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    return mqttClient.connect(MQTT_CLIENT_ID);
}

bool MqttService::isConnected() {
    return WiFi.status() == WL_CONNECTED && mqttClient.connected();
}

void MqttService::loop() {
    if (mqttClient.connected()) {
        mqttClient.loop();
    }
}

bool MqttService::publishLevel(float level) {
    /*if (!mqttClient.connected()) {
        return false;
    }

    char payload[24];
    snprintf(payload, sizeof(payload), "%.2f", level);

    return mqttClient.publish(TOPIC_LEVEL, payload);*/

     if (!mqttClient.connected()) {
        return false;
    }

    char payload[24];
    snprintf(payload, sizeof(payload), "%.2f", level);

    unsigned long start = micros();

    bool result = mqttClient.publish(TOPIC_LEVEL, payload);

    unsigned long duration = micros() - start;

    Serial.print("[MQTT] Publish duration: ");
    Serial.print(duration);
    Serial.println(" us");

    return result;
}

void MqttService::disconnect() {
    if (mqttClient.connected()) {
        mqttClient.disconnect();
    }
    WiFi.disconnect();
}

bool MqttService::isWifiConnected() {
    return WiFi.status() == WL_CONNECTED;
}