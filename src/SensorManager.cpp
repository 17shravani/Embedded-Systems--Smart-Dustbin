#include "SensorManager.h"

SensorManager::SensorManager(uint8_t hTrig, uint8_t hEcho, uint8_t lTrig, uint8_t lEcho, float binHeight, float offset)
    : _handTrig(hTrig), _handEcho(hEcho), _levelTrig(lTrig), _levelEcho(lEcho),
      _binHeightCm(binHeight), _sensorOffsetCm(offset), _filterIdx(0) {
    for (int i = 0; i < FILTER_WINDOW; i++) {
        _levelBuffer[i] = binHeight;
    }
}

void SensorManager::begin() {
    pinMode(_handTrig, OUTPUT);
    pinMode(_handEcho, INPUT);
    pinMode(_levelTrig, OUTPUT);
    pinMode(_levelEcho, INPUT);
}

float SensorManager::triggerUltrasonic(uint8_t trigPin, uint8_t echoPin) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 25000);
    if (duration == 0) return 400.0f;
    return (duration * 0.0343f) / 2.0f;
}

float SensorManager::readHandDistance() {
    return triggerUltrasonic(_handTrig, _handEcho);
}

float SensorManager::readWasteDistanceFiltered() {
    float raw = triggerUltrasonic(_levelTrig, _levelEcho);
    if (raw > 0.5f && raw < 400.0f) {
        _levelBuffer[_filterIdx] = raw;
        _filterIdx = (_filterIdx + 1) % FILTER_WINDOW;
    }
    float sum = 0.0f;
    for (int i = 0; i < FILTER_WINDOW; i++) {
        sum += _levelBuffer[i];
    }
    return sum / (float)FILTER_WINDOW;
}

float SensorManager::calculateFillPercentage(float measuredDistanceCm) {
    float effectiveHeight = _binHeightCm - _sensorOffsetCm;
    float wasteDepth = _binHeightCm - measuredDistanceCm;

    if (wasteDepth <= 0.0f) return 0.0f;
    if (wasteDepth >= effectiveHeight) return 100.0f;

    float pct = (wasteDepth / effectiveHeight) * 100.0f;
    return constrain(pct, 0.0f, 100.0f);
}
