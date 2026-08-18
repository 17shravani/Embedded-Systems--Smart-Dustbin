/*
  ========================================================================================
  Project Name   : Smart Dustbin – Arduino UNO Standard Edition
  Author         : Embedded Systems Team / Shravani Gadekar
  Target Board   : Arduino UNO / Nano / Mega (ATmega328P)
  Components     : 2x HC-SR04 Ultrasonic Sensors, SG90 Servo, Buzzer, Green/Red LEDs
  ========================================================================================
*/

#include <Servo.h>

// Pin Configuration for Arduino UNO
const int PIN_HAND_TRIG   = 2;
const int PIN_HAND_ECHO   = 3;
const int PIN_LEVEL_TRIG  = 4;
const int PIN_LEVEL_ECHO  = 5;

const int PIN_SERVO       = 9;
const int PIN_LED_GREEN   = 10;
const int PIN_LED_RED     = 11;
const int PIN_BUZZER      = 12;

// Thresholds & Constants
const float BIN_HEIGHT_CM       = 35.0; // Total height of the bin in cm
const float HAND_THRESHOLD_CM   = 15.0; // Hand proximity trigger distance
const float FULL_THRESHOLD_PCT  = 85.0; // Percentage to declare bin full
const unsigned long LID_DELAY_MS= 3000; // Stay open for 3 seconds

Servo lidServo;

void setup() {
  Serial.begin(9600);

  pinMode(PIN_HAND_TRIG, OUTPUT);
  pinMode(PIN_HAND_ECHO, INPUT);
  pinMode(PIN_LEVEL_TRIG, OUTPUT);
  pinMode(PIN_LEVEL_ECHO, INPUT);

  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  lidServo.attach(PIN_SERVO);
  lidServo.write(0); // Lid closed

  // Self-test
  digitalWrite(PIN_LED_GREEN, HIGH);
  digitalWrite(PIN_LED_RED, HIGH);
  digitalWrite(PIN_BUZZER, HIGH);
  delay(200);
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  Serial.println(F("Smart Dustbin - Arduino UNO Ready"));
}

float measureDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) return 400.0;
  return (duration * 0.0343) / 2.0;
}

void loop() {
  // 1. Measure Distances
  float handDistance = measureDistance(PIN_HAND_TRIG, PIN_HAND_ECHO);
  float wasteDistance = measureDistance(PIN_LEVEL_TRIG, PIN_LEVEL_ECHO);

  // 2. Compute Fill Percentage
  float fillDepth = BIN_HEIGHT_CM - wasteDistance;
  if (fillDepth < 0) fillDepth = 0;
  float fillPct = (fillDepth / BIN_HEIGHT_CM) * 100.0;
  if (fillPct > 100.0) fillPct = 100.0;

  bool isFull = (fillPct >= FULL_THRESHOLD_PCT);

  // 3. Hand Detection & Lid Control
  if (handDistance <= HAND_THRESHOLD_CM && handDistance > 1.0) {
    Serial.println(F("Hand Detected -> Opening Lid"));
    lidServo.write(90);
    delay(LID_DELAY_MS);
    lidServo.write(0);
    Serial.println(F("Closing Lid"));
  }

  // 4. Alert Handling
  if (isFull) {
    digitalWrite(PIN_LED_RED, HIGH);
    digitalWrite(PIN_LED_GREEN, LOW);
    digitalWrite(PIN_BUZZER, HIGH);
    delay(100);
    digitalWrite(PIN_BUZZER, LOW);
  } else {
    digitalWrite(PIN_LED_RED, LOW);
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_BUZZER, LOW);
  }

  // 5. Serial Telemetry
  Serial.print(F("Hand: ")); Serial.print(handDistance, 1); Serial.print(F("cm | "));
  Serial.print(F("Waste Dist: ")); Serial.print(wasteDistance, 1); Serial.print(F("cm | "));
  Serial.print(F("Fill: ")); Serial.print(fillPct, 1); Serial.print(F("% | "));
  Serial.println(isFull ? F("[BIN FULL!]") : F("[OK]"));

  delay(200);
}
