#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ============================================================================
// HARDWARE PIN DEFINITIONS (ESP32)
// ============================================================================
#define PIN_HAND_TRIG       5
#define PIN_HAND_ECHO       18

#define PIN_LEVEL_TRIG      19
#define PIN_LEVEL_ECHO      23

#define PIN_SERVO_LID       13
#define PIN_LED_GREEN       4
#define PIN_LED_RED         2
#define PIN_BUZZER          15

#define PIN_OLED_SDA        21
#define PIN_OLED_SCL        22

// ============================================================================
// CALIBRATION AND THRESHOLD CONSTANTS
// ============================================================================
#define BIN_HEIGHT_DEFAULT_CM       40.0f
#define SENSOR_CLEARANCE_OFFSET_CM  2.0f
#define HAND_DETECTION_DIST_CM      15.0f
#define FULL_BIN_PERCENT_THRESHOLD  85.0f
#define WARN_BIN_PERCENT_THRESHOLD  70.0f

#define LID_OPEN_DURATION_MS        3500UL
#define SENSOR_READ_INTERVAL_MS     150UL
#define TELEMETRY_INTERVAL_MS       1000UL

#define SERVO_POS_CLOSED            0
#define SERVO_POS_OPEN              95

#endif // CONFIG_H
