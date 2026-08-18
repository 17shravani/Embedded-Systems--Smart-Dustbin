#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Arduino.h>
#include "Config.h"

class SensorManager {
private:
    uint8_t _handTrig, _handEcho;
    uint8_t _levelTrig, _levelEcho;
    float _binHeightCm;
    float _sensorOffsetCm;

    static const int FILTER_WINDOW = 5;
    float _levelBuffer[FILTER_WINDOW];
    int _filterIdx;

    float triggerUltrasonic(uint8_t trigPin, uint8_t echoPin);

public:
    SensorManager(uint8_t hTrig, uint8_t hEcho, uint8_t lTrig, uint8_t lEcho, float binHeight, float offset);
    void begin();
    float readHandDistance();
    float readWasteDistanceFiltered();
    float calculateFillPercentage(float measuredDistanceCm);
};

#endif // SENSOR_MANAGER_H
