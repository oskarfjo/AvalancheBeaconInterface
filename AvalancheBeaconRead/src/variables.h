#ifndef VARIABLES_H
#define VARIABLES_H

#include <Arduino.h>
#include <vector>

struct SensorHistory
{
    std::vector<float> rssiStored;
};

struct AngleVals
{
    bool onFlag = false;
    int sensorValues[5];
};

extern SensorHistory sensorHistory;
extern AngleVals angleVals;

#endif