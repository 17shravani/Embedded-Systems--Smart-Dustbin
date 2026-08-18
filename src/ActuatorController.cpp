#include "ActuatorController.h"

ActuatorController::ActuatorController(uint8_t servoPin, uint8_t greenPin, uint8_t redPin, uint8_t buzzerPin)
    : _servoPin(servoPin), _greenLedPin(greenPin), _redLedPin(redPin), _buzzerPin(buzzerPin), _isLidOpen(false) {}

void ActuatorController::begin() {
    pinMode(_greenLedPin, OUTPUT);
    pinMode(_redLedPin, OUTPUT);
    pinMode(_buzzerPin, OUTPUT);

    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);
    _servo.setPeriodHertz(50);
    _servo.attach(_servoPin, 500, 2400);
    setLid(false);
}

void ActuatorController::setLid(bool open) {
    if (open) {
        _servo.write(SERVO_POS_OPEN);
        _isLidOpen = true;
    } else {
        _servo.write(SERVO_POS_CLOSED);
        _isLidOpen = false;
    }
}

void ActuatorController::updateAlerts(bool isFull, bool isWarning) {
    if (isFull) {
        digitalWrite(_redLedPin, HIGH);
        digitalWrite(_greenLedPin, LOW);
        digitalWrite(_buzzerPin, (millis() % 600 < 300) ? HIGH : LOW);
    } else if (isWarning) {
        digitalWrite(_redLedPin, (millis() % 1000 < 500) ? HIGH : LOW);
        digitalWrite(_greenLedPin, HIGH);
        digitalWrite(_buzzerPin, LOW);
    } else {
        digitalWrite(_redLedPin, LOW);
        digitalWrite(_greenLedPin, HIGH);
        digitalWrite(_buzzerPin, LOW);
    }
}

void ActuatorController::performSelfTest() {
    for (int i = 0; i < 3; i++) {
        digitalWrite(_greenLedPin, HIGH);
        digitalWrite(_redLedPin, HIGH);
        digitalWrite(_buzzerPin, HIGH);
        delay(70);
        digitalWrite(_greenLedPin, LOW);
        digitalWrite(_redLedPin, LOW);
        digitalWrite(_buzzerPin, LOW);
        delay(70);
    }
    digitalWrite(_greenLedPin, HIGH);
}
