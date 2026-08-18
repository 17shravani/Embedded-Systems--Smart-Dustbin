# Circuit Diagram & Hardware Wiring Guide

This document provides complete, pin-by-pin hardware interfacing instructions for both **ESP32 Dev Module** (Advanced IoT Edition) and **Arduino UNO** (Standard Edition).

---

## 1. Master Pinout Table (ESP32 Dev Module)

| Component | Pin Name | Connected to ESP32 Pin | Logic Voltage / Type | Notes |
| :--- | :--- | :--- | :--- | :--- |
| **HC-SR04 (Hand Sensor)** | VCC | `5V / VIN` | 5.0V DC | Power supply |
| | GND | `GND` | Common Ground | Ground plane |
| | TRIG | `GPIO 5` | 3.3V Output | 10µs ultrasonic trigger pulse |
| | ECHO | `GPIO 18` | 3.3V / 5V Input | Echo pulse width return |
| **HC-SR04 (Waste Level)**| VCC | `5V / VIN` | 5.0V DC | Power supply |
| | GND | `GND` | Common Ground | Ground plane |
| | TRIG | `GPIO 19` | 3.3V Output | 10µs ultrasonic trigger pulse |
| | ECHO | `GPIO 23` | 3.3V / 5V Input | Echo pulse width return |
| **SG90 / MG995 Servo** | V+ (Red) | `5V / VIN` | 5.0V DC | Dedicated 5V current line |
| | GND (Brown/Black)| `GND` | Common Ground | Ground line |
| | PWM (Orange/Yellow)| `GPIO 13` | 50Hz PWM Output | Controls angle (0° to 95°) |
| **I2C OLED (SSD1306)** | VCC | `3.3V` | 3.3V DC | Display power |
| | GND | `GND` | Common Ground | Ground |
| | SDA | `GPIO 21` | I2C Data | Hardware I2C SDA |
| | SCL | `GPIO 22` | I2C Clock | Hardware I2C SCL |
| **Green LED (Normal OK)**| Anode (+) | `GPIO 4` | 3.3V Output (via 220Ω) | System Ready / Normal Fill |
| | Cathode (-) | `GND` | Ground via Resistor | 220Ω current limiting |
| **Red LED (Full Alert)** | Anode (+) | `GPIO 2` | 3.3V Output (via 220Ω) | Full bin warning indicator |
| | Cathode (-) | `GND` | Ground via Resistor | 220Ω current limiting |
| **Active Piezo Buzzer** | Positive (+) | `GPIO 15` | 3.3V / 5V Output | Frequency / Beep alert |
| | Negative (-) | `GND` | Common Ground | Ground line |

---

## 2. Arduino UNO Pinout Table (Standard Edition)

| Component | Pin Name | Arduino UNO Pin | Type | Notes |
| :--- | :--- | :--- | :--- | :--- |
| **Hand Sensor (HC-SR04)** | TRIG | `D2` | Digital Output | Trigger |
| | ECHO | `D3` | Digital Input | Echo pulse |
| **Level Sensor (HC-SR04)**| TRIG | `D4` | Digital Output | Trigger |
| | ECHO | `D5` | Digital Input | Echo pulse |
| **Servo Motor (SG90)** | Signal (PWM) | `D9` | Timer1 PWM Output | 0° to 90° |
| **Green LED** | Anode (+) | `D10` | Digital Output (220Ω) | Ready indicator |
| **Red LED** | Anode (+) | `D11` | Digital Output (220Ω) | Full alert |
| **Active Buzzer** | Positive (+) | `D12` | Digital Output | Sound alarm |

---

## 3. Power Distribution & Noise Decoupling Best Practices

1. **Servo Power Spikes:** Servo motors draw transient surge currents (> 500mA under load). When running on real hardware, place a **100µF to 470µF electrolytic capacitor** across the 5V and GND rail near the servo to suppress voltage drops.
2. **Common Ground:** All sensor grounds, servo ground, and microcontroller GND must be tied together into a single star-ground.
3. **HC-SR04 Voltage Compatibility:** When using a 5V HC-SR04 with ESP32 (3.3V logic), a 1kΩ / 2kΩ voltage divider on the ECHO pin is good practice for real hardware longevity, though 5V-tolerant level shifters or 3.3V-compatible sensors (like RCWL-1601 / HC-SR04+) can also be used directly.
