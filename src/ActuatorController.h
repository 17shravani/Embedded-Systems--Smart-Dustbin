#ifndef ACTUATOR_CONTROLLER_H
#define ACTUATOR_CONTROLLER_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "Config.h"

class ActuatorController {
private:
    uint8_t _servoPin;
    uint8_t _greenLedPin;
    uint8_t _redLedPin;
    uint8_t _buzzerPin;
    Servo _servo;
    bool _isLidOpen;

public:
    ActuatorController(uint8_t servoPin, uint8_t greenPin, uint8_t redPin, uint8_t buzzerPin);
    void begin();
    void setLid(bool open);
    bool isLidOpen() const { return _isLidOpen; }
    void updateAlerts(bool isFull, bool isWarning);
    void performSelfTest();
};

#endif // ACTUATOR_CONTROLLER_H
