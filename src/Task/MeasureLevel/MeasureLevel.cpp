#include "MeasureLevel.h"

void MeasureLevel::tick()
{
    if(sensorDdd->readDistanceAvarage(measure)){
        State::setLevelWater(measure);
    }
}