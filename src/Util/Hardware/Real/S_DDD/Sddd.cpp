#include "Sddd.h"

void Sddd::init(int pin)
{
    pinMode(P_S_DDD_TRIG, OUTPUT);
    pinMode(P_S_DDD_ECHO, INPUT);
    digitalWrite(P_S_DDD_TRIG, LOW);
}

float Sddd::readDistance()
{
    digitalWrite(P_S_DDD_TRIG, LOW);
    delayMicroseconds(2);

    digitalWrite(P_S_DDD_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(P_S_DDD_TRIG, LOW);

    unsigned long duration = pulseIn(P_S_DDD_ECHO, HIGH, 8000UL);

    if (duration == 0) {
        return -1.0f;
    }
    lastDistance = duration * 0.0343f / 2.0f;
    return lastDistance;
}

bool Sddd::readDistanceAvarage(float &avarage, int samples)
{
    if (samples <= 0) {
        return false;
    }

    float distance = readDistance();

    // Ignore invalid measurements
    if (distance < 0.0f) {
        return false;
    }

    count++;
    totalDistance += distance;

    if (count >= samples) {
        avarage = totalDistance / count;
        lastDistance = avarage;

        count = 0;
        totalDistance = 0.0f;

        return true;
    }

    return false;
}

void Sddd::printDistanceDebug() const
{
    Serial.print("Distance: ");
    Serial.println(lastDistance);
}
