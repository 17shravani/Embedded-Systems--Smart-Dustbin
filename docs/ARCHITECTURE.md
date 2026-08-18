# System Architecture & Technical Specifications

## 1. System Overview

The **Smart Dustbin – Industry-Oriented Embedded System** is an autonomous IoT edge device that solves two core problems:
1. **Sanitary Touchless Waste Disposal:** Uses front-facing ultrasonic proximity sensing to open and close the lid via a servo motor automatically.
2. **Real-Time Bin Fill Monitoring & Predictive Alerts:** Uses a downward-facing ultrasonic sensor inside the container to calculate waste level depth, percentage fill rate, and trigger localized (OLED, LED, buzzer) and network (HTTP Web Dashboard / JSON API) alerts.

---

## 2. Layered Architecture

```
+-------------------------------------------------------------------------------+
|                       APPLICATION & TELEMETRY LAYER                           |
|   - Responsive Web Dashboard (HTML5/CSS3/JS)                                  |
|   - REST API Endpoints (/api/data, /toggle_lid)                               |
|   - 0.96" I2C OLED Telemetry UI (Fill %, Distance, Status, IP)                |
|   - Serial JSON Logger (115200 baud)                                          |
+-------------------------------------------------------------------------------+
                                      |
                                      v
+-------------------------------------------------------------------------------+
|                       BUSINESS LOGIC & STATE MACHINE                          |
|   - Dual-Condition Hand Proximity Trigger (<= 15 cm -> Lid Open)              |
|   - Auto-Close Timeout Manager (3.5s non-blocking delay)                      |
|   - 5-Sample Moving Average Filter for Waste Level Measurement                |
|   - Dynamic Fill Rate Calculation Formula Engine                              |
|   - 3-Tier Alert System (Normal <70%, Warning 70-85%, Critical Full >=85%)    |
+-------------------------------------------------------------------------------+
                                      |
                                      v
+-------------------------------------------------------------------------------+
|                       HARDWARE ABSTRACTION LAYER (HAL)                        |
|   - SensorManager (HC-SR04 pulseIn timing & speed of sound physics)           |
|   - ActuatorController (ESP32 PWM Servo, Active Buzzer modulation, LEDs)      |
|   - DisplayManager (Adafruit SSD1306 / GFX graphic buffers)                   |
|   - WiFi Subsystem (ESP32 SoftAP Mode / IEEE 802.11 b/g/n)                    |
+-------------------------------------------------------------------------------+
                                      |
                                      v
+-------------------------------------------------------------------------------+
|                       PHYSICAL SENSORS & ACTUATORS                            |
|   - 2x HC-SR04 Transceivers (40 kHz Ultrasonic Piezos)                        |
|   - SG90 / MG995 Micro Servo Motor (50 Hz PWM)                                |
|   - SSD1306 Monochrome 128x64 OLED (I2C Bus @ 400 kHz)                       |
|   - Status LEDs & Active Piezo Sounder                                        |
+-------------------------------------------------------------------------------+
```

---

## 3. Input / Output Signal Mapping Table

| Subsystem | Signal Name | Type | Direction | Range / Values | Functional Purpose |
| :--- | :--- | :--- | :--- | :--- | :--- |
| Hand Sensor | `TRIG_HAND` | Digital | Output | 10µs High Pulse | Triggers 40kHz sonic burst |
| Hand Sensor | `ECHO_HAND` | Digital Pulse | Input | 115µs to 25000µs | Time-of-flight echo return |
| Level Sensor | `TRIG_LEVEL` | Digital | Output | 10µs High Pulse | Triggers internal depth probe |
| Level Sensor | `ECHO_LEVEL` | Digital Pulse | Input | 115µs to 25000µs | Internal depth time-of-flight |
| Lid Actuator | `SERVO_PWM` | PWM (50Hz) | Output | 500µs - 2400µs pulse | Sets lid to 0° (closed) or 95° (open) |
| Display | `I2C_SDA/SCL`| Serial Bus | Bidirectional| 400 kbps Fast Mode | Updates 128x64 pixels on OLED |
| Status Visual | `LED_GREEN` | Digital | Output | HIGH / LOW | Lights when bin < 85% full |
| Alert Visual | `LED_RED` | Digital / Blink| Output | HIGH / LOW / Blink | Blinks at warning, solid at full |
| Alert Audio | `BUZZER` | Digital Square | Output | 0 to 3.3V Pattern | Pulsed audio chirp when full |
| Telemetry | `WiFi 802.11`| RF / TCP-IP | Bidirectional| Port 80 HTTP | Serves JSON and Web UI |

---

## 4. State Transition Diagram

```mermaid
stateDiagram-v2
    [*] --> BOOT_INIT : Power On
    BOOT_INIT --> NORMAL_STANDBY : Peripherals OK & Self-Test Complete

    NORMAL_STANDBY --> LID_OPENING : Hand Detected (<= 15cm)
    LID_OPENING --> LID_HOLD : Reached 95° Angle
    LID_HOLD --> LID_CLOSING : Timeout (3.5s) & No Hand
    LID_CLOSING --> NORMAL_STANDBY : Reached 0° Angle

    NORMAL_STANDBY --> WARNING_STATE : Waste Level >= 70%
    WARNING_STATE --> FULL_ALERT_STATE : Waste Level >= 85%
    FULL_ALERT_STATE --> WARNING_STATE : Waste Emptied (< 85%)
    WARNING_STATE --> NORMAL_STANDBY : Waste Emptied (< 70%)

    FULL_ALERT_STATE --> LID_OPENING : Hand Detected (Lid operates even when full)
```
