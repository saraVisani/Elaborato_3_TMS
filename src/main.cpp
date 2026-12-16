#include <Configuration/Includes.h>

RealTimer timer;
Scheduler scheduler(timer);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("=== TMS ESP32-S3 START ===");
  hw->initAllHardware();
  float temp = 0.0f;
  while(sensorDdd->readDistanceAvarage(temp) == false){
    Serial.println("not finished");
  }
  State::setFloorLevel(temp);
  Serial.println("temp");
  Serial.println(temp);
  scheduler.init(10);
  Task* checkTask = new CheckConnection();
  checkTask->init(20);
  scheduler.addTask(checkTask);
  Task* measureTask = new MeasureLevel();
  measureTask->init(10);
  scheduler.addTask(measureTask);
  Task* ioTask = new InputOutput();
  ioTask->init(50);
  scheduler.addTask(ioTask);
}

void loop() {
  scheduler.schedule();
}