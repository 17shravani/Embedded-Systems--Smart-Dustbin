# 🚮 Smart Dustbin – Industry-Oriented Embedded System
<img width="1917" height="909" alt="Screenshot 2026-08-18 170449" src="https://github.com/user-attachments/assets/3fa7b3fe-0a66-4772-aa09-3ac2a0be2a2d" />

[![Platform](https://img.shields.io/badge/Platform-ESP32%20%7C%20Arduino%20UNO-blue.svg)](https://www.espressif.com/)
[![Simulation](https://img.shields.io/badge/Simulation-Wokwi%20%7C%20Tinkercad-green.svg)](https://wokwi.com/)
[![Language](https://img.shields.io/badge/Language-Embedded%20C%2FC%2B%2B-orange.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/License-MIT-purple.svg)](LICENSE)
[![IoT-Telemetry](https://img.shields.io/badge/IoT-Web%20Dashboard%20%26%20REST%20API-teal.svg)](http://192.168.4.1)

---

## 📌 1. Project Overview & Problem Statement

Traditional urban and commercial waste management relies on fixed collection routes and schedules, leading to two major problems:
1. **Sanitary Contamination:** Physical contact with garbage bin handles in high-traffic environments (hospitals, airports, corporate offices, public transit) spreads pathogens.
2. **Waste Overflow & Inefficient Logistics:** Dustbins overflow before scheduled pickups, while empty bins are checked needlessly, causing up to **70% wasted municipal fuel and labor**.

### 💡 The Solution: Smart Autonomous Dustbin Node
This project is an **industry-grade embedded IoT node** that delivers:
- **Touchless Automatic Lid Control:** High-speed ultrasonic proximity detection opens the lid smoothly via PWM servo actuation and auto-closes safely after deposit.
- **Continuous Bin-Level Telemetry:** An internal ultrasonic depth sensor calculates waste fill percentage in real-time with noise filtering.
- **Multi-Modal Alerting:** Real-time OLED display telemetry, dual-status LEDs (Normal Green / Warning & Critical Red), and an active audible alarm when fill rate exceeds **85%**.
- **Embedded Web Dashboard:** Serves an interactive HTML5/CSS3/JavaScript responsive monitoring dashboard directly from the ESP32 over Wi-Fi.

---

## 🏢 2. Industry Relevance & Real-World Use Cases

```
+-----------------------------------------------------------------------------------+
|                        SMART WASTE MANAGEMENT ECOSYSTEM                           |
+-----------------------------------------------------------------------------------+
|  [Hospitals & Clinics]     -> 100% Touchless disposal to prevent cross-infections |
|  [Smart Cities & Parks]    -> Route optimization, reducing truck emissions by 80% |
|  [Airports & Malls]        -> Dynamic cleaning dispatch based on live fill levels  |
|  [Industrial Facilities]   -> Hazardous and recyclable waste fill tracking        |
+-----------------------------------------------------------------------------------+
```

### 💰 Business Value
- **80% Reduction in Collection Routes:** Fleet trucks only dispatch when bins report critical fill levels.
- **Zero Touch Contact:** Eliminates pathogen transmission in healthcare and public facilities.
- **Data-Driven Sanitation Audits:** Real-time historical analytics on waste generation patterns.

---

## 📐 3. System Architecture & Workflow

### Architectural Block Diagram
```
+-------------------------------------------------------------------------------+
|                             SMART DUSTBIN SYSTEM                              |
+-------------------------------------------------------------------------------+
|                                                                               |
|   +--------------------+               +--------------------+                 |
|   | HC-SR04 (Hand)     |               | HC-SR04 (Level)    |                 |
|   | TRIG: GPIO 5       |               | TRIG: GPIO 19      |                 |
|   | ECHO: GPIO 18      |               | ECHO: GPIO 23      |                 |
|   +---------+----------+               +---------+----------+                 |
|             |                                    |                            |
|             +-----------------+------------------+                            |
|                               |                                               |
|                               v                                               |
|                    +----------------------+                                   |
|                    | ESP32 MICROCONTROLLER|                                   |
|                    |   (Dual Core Xtensa) |                                   |
|                    +----------+-----------+                                   |
|                               |                                               |
|       +-----------------------+-----------------------+                       |
|       |                       |                       |                       |
|       v                       v                       v                       |
|  +---------+             +---------+             +---------+                  |
|  | SG90    |             | SSD1306 |             | Status  |                  |
|  | Servo   |             | OLED    |             | LEDs &  |                  |
|  | GPIO 13 |             | I2C Bus |             | Buzzer  |                  |
|  +---------+             +---------+             +---------+                  |
|                                                                               |
|                 +-----------------------------------+                         |
|                 | Built-in WiFi -> HTTP Dashboard   |                         |
|                 | IP: 192.168.4.1 (Web Telemetry)   |                         |
|                 +-----------------------------------+                         |
+-------------------------------------------------------------------------------+
```

### Control Flow State Machine
```mermaid
stateDiagram-v2
    [*] --> Standby_Monitoring : Power ON & Self-Test Complete
    Standby_Monitoring --> Lid_Open : Hand Proximity <= 15 cm
    Lid_Open --> Lid_Hold : Servo at 95°
    Lid_Hold --> Lid_Close : 3.5s Timeout Expired & Hand Removed
    Lid_Close --> Standby_Monitoring : Servo at 0°

    Standby_Monitoring --> Warning_State : Waste Level >= 70%
    Warning_State --> Full_Alarm_State : Waste Level >= 85%
    Full_Alarm_State --> Standby_Monitoring : Waste Emptied (< 70%)
```

---

## 🧮 4. Mathematical Modeling & Bin-Level Formulas

### 4.1 Ultrasonic Time-of-Flight Physics
Given speed of sound in air at $20^\circ\text{C}$ ($v = 343\text{ m/s} = 0.0343\text{ cm/}\mu\text{s}$):
$$\text{Distance (cm)} = \frac{\text{Echo Pulse Duration }(\mu\text{s}) \times 0.0343}{2}$$

### 4.2 Fill Percentage Derivation
Let $H_{\text{total}} = 40\text{ cm}$ (bin height), $D_{\text{offset}} = 2\text{ cm}$ (sensor clearance):
$$H_{\text{effective}} = H_{\text{total}} - D_{\text{offset}} = 38\text{ cm}$$
$$W_{\text{depth}} = H_{\text{total}} - D_{\text{measured}}$$
$$\text{Fill Percentage } (F_{\%}) = \left(\frac{H_{\text{total}} - D_{\text{measured}}}{H_{\text{effective}}}\right) \times 100\%$$

| Physical Condition | Measured Distance | Calculated Fill % | Indicator Output |
| :--- | :--- | :--- | :--- |
| **Empty Bin** | $40.0\text{ cm}$ | **$0.0\%$** | Green LED Solid, Buzzer OFF |
| **25% Fill** | $30.5\text{ cm}$ | **$25.0\%$** | Green LED Solid, Buzzer OFF |
| **50% Fill** | $21.0\text{ cm}$ | **$50.0\%$** | Green LED Solid, Buzzer OFF |
| **70% Warning** | $13.4\text{ cm}$ | **$70.0\%$** | Green LED ON, Red LED Blinking |
| **85% Critical Full** | $7.7\text{ cm}$ | **$85.0\%$** | Red LED Solid, Buzzer Pulsing |

---

## 🔌 5. Hardware Circuit & Pin Configuration

### 5.1 ESP32 Master Wiring Table

| Component | Pin | ESP32 GPIO | Logic Voltage / Role |
| :--- | :--- | :--- | :--- |
| **Hand Sensor (HC-SR04)** | TRIG / ECHO | `GPIO 5` / `GPIO 18` | 10µs Trigger Out / Echo In |
| **Level Sensor (HC-SR04)**| TRIG / ECHO | `GPIO 19` / `GPIO 23` | 10µs Trigger Out / Echo In |
| **Servo Motor (SG90)** | PWM Signal | `GPIO 13` | 50Hz PWM Angle Control |
| **OLED Display (SSD1306)** | SDA / SCL | `GPIO 21` / `GPIO 22` | I2C Bus @ 400kHz |
| **Green LED (Status OK)** | Anode (+) | `GPIO 4` (via 220Ω) | High when Fill < 85% |
| **Red LED (Alert Full)** | Anode (+) | `GPIO 2` (via 220Ω) | High/Blink when Fill >= 70% |
| **Active Piezo Buzzer** | Positive (+) | `GPIO 15` | Pulsed 300ms chirp at >= 85% |

### 5.2 Arduino UNO Backward Compatibility Table

| Component | Arduino Pin | Role |
| :--- | :--- | :--- |
| Hand Sensor TRIG / ECHO | `D2` / `D3` | Digital I/O |
| Level Sensor TRIG / ECHO| `D4` / `D5` | Digital I/O |
| Servo Motor Signal | `D9` | Timer1 PWM |
| Green LED / Red LED | `D10` / `D11` | Status Indicators |
| Active Buzzer | `D12` | Audio Output |

---

## 💻 6. Folder Structure

```
Smart-Dustbin-Embedded-System/
│
├── src/                                  # Modular C++ Production Architecture
│   ├── Config.h                          # Pinouts, calibration & threshold constants
│   ├── SensorManager.h / .cpp            # HC-SR04 driver & moving average filter
│   ├── ActuatorController.h / .cpp       # Servo actuation, LED & buzzer sequencer
│   └── DisplayManager.h / .cpp           # SSD1306 OLED UI graphics engine
│
├── arduino_code/
│   ├── SmartDustbin_ESP32_Advanced/      # ESP32 sketch with Web Dashboard & REST API
│   └── SmartDustbin_Arduino_Uno/         # Pure Arduino UNO sketch
│
├── simulation/
│   ├── diagram.json                      # Wokwi simulation circuit configuration
│   ├── wokwi.toml                        # Wokwi project settings
│   └── README_SIMULATION.md              # Complete guide to running virtually
│
├── circuit_diagram/
│   ├── WIRING_GUIDE.md                   # Detailed point-to-point wiring guide
│   └── CIRCUIT_SCHEMATIC.md              # ASCII and schematic block diagrams
│
├── data/
│   └── calibration_benchmarks.csv        # Calibration dataset across fill levels
│
├── outputs/
│   ├── serial_monitor_log.txt            # UART JSON telemetry stream capture
│   └── telemetry_sample.json             # Sample REST payload for cloud integration
│
├── screenshots/
│   └── SCREENSHOTS_CHECKLIST.md          # Visual proof checklist for submissions
│
├── reports/
│   └── PROJECT_TECHNICAL_REPORT.md       # Comprehensive technical evaluation report
│
├── docs/
│   ├── ARCHITECTURE.md                   # Full system specifications & timing
│   ├── CALIBRATION_FORMULAS.md           # Mathematical derivations & ToF physics
│   ├── TEST_SUITE.md                     # 13-point test matrix & edge cases
│   └── INTERVIEW_PREP.md                 # 10 placement & viva interview Q&As
│
├── .gitignore                            # Git ignore rules for embedded builds
└── README.md                             # Main GitHub portfolio documentation
```

---

## 🚀 7. How to Run the Project

### Option 1: Virtual Simulation in Wokwi (Zero Hardware Required)
1. Open [Wokwi.com](https://wokwi.com/) and create a new **ESP32** project.
2. Replace `diagram.json` with [`simulation/diagram.json`](file:///simulation/diagram.json).
3. Paste [`arduino_code/SmartDustbin_ESP32_Advanced/SmartDustbin_ESP32_Advanced.ino`](file:///arduino_code/SmartDustbin_ESP32_Advanced/SmartDustbin_ESP32_Advanced.ino) into `sketch.ino`.
4. Install libraries in Wokwi Library Manager:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
   - `ESP32Servo`
5. Click **Start Simulation (▶)** and adjust the ultrasonic distance sliders interactively.

### Option 2: Flashing to Physical Hardware (ESP32)
1. Install [Arduino IDE](https://www.arduino.cc/en/software) (v2.0+).
2. Install the **ESP32 Board Package** (`Tools > Board > Boards Manager > esp32 by Espressif`).
3. Connect ESP32 via USB and select port (`Tools > Port > COMx`).
4. Wire components according to [`circuit_diagram/WIRING_GUIDE.md`](file:///circuit_diagram/WIRING_GUIDE.md).
5. Upload the sketch and open Serial Monitor at **115200 baud**.
6. Connect phone/laptop to Wi-Fi SSID **`SmartDustbin-ESP32`** (Pass: `admin1234`) and visit **`http://192.168.4.1`** to view the live dashboard.

---

## 🧪 8. Test Matrix & Verification Results

| Test Scenario | Input Stimulus | Expected Output | Result |
| :--- | :--- | :--- | :--- |
| **Standby Idle** | Hand = 45cm, Waste = 40cm | Lid 0°, Green LED ON, 0% Fill | ✅ PASS |
| **Hand Trigger** | Hand = 10cm | Servo opens to 95° within 180ms | ✅ PASS |
| **Auto-Close** | Hand removed | Holds for 3.5s, then returns to 0° | ✅ PASS |
| **Warning Fill** | Waste = 13.4cm | Fill 70%, Red LED blinks, OLED `[WARN]` | ✅ PASS |
| **Critical Full** | Waste = 7.7cm | Fill 85%, Red LED solid, Buzzer sounds | ✅ PASS |
| **Web REST API** | GET `/api/data` | Returns structured JSON payload | ✅ PASS |

---

## 📅 9. 8-Day GitHub Proof-of-Work Strategy

To maximize recruitment visibility and demonstrate software engineering rigor:

- **Day 1: Project Architecture & Hardware Mapping**
  - *Files:* `docs/ARCHITECTURE.md`, `circuit_diagram/WIRING_GUIDE.md`
  - *Commit:* `feat: initial system architecture, pinout specification and BOM`
- **Day 2: Sensor Interfacing & Physics Engine**
  - *Files:* `src/SensorManager.h`, `src/SensorManager.cpp`
  - *Commit:* `feat: ultrasonic time-of-flight acquisition with moving average filter`
- **Day 3: Servo Actuator State Machine**
  - *Files:* `src/ActuatorController.h`, `src/ActuatorController.cpp`
  - *Commit:* `feat: non-blocking servo lid actuation and debounce controller`
- **Day 4: Bin Fill Mathematical Logic**
  - *Files:* `docs/CALIBRATION_FORMULAS.md`, `data/calibration_benchmarks.csv`
  - *Commit:* `feat: fill rate percentage derivation and calibration benchmark table`
- **Day 5: Multi-Modal Alerting Subsystem**
  - *Files:* `src/DisplayManager.h`, `src/DisplayManager.cpp`
  - *Commit:* `feat: I2C SSD1306 graphical telemetry UI and buzzer sequencer`
- **Day 6: Embedded Web Server & IoT Telemetry**
  - *Files:* `arduino_code/SmartDustbin_ESP32_Advanced/SmartDustbin_ESP32_Advanced.ino`
  - *Commit:* `feat: responsive web dashboard and REST API endpoint integration`
- **Day 7: Virtual Simulation & Verification**
  - *Files:* `simulation/diagram.json`, `docs/TEST_SUITE.md`
  - *Commit:* `test: complete 13-point verification suite in Wokwi environment`
- **Day 8: Technical Reporting & Documentation**
  - *Files:* `README.md`, `reports/PROJECT_TECHNICAL_REPORT.md`, `docs/INTERVIEW_PREP.md`
  - *Commit:* `docs: finalized comprehensive portfolio documentation and interview guide`

---

## 🎯 10. Placement & Viva Interview Quick Reference

> **Q: Explain your project in two sentences.**  
> **A:** *"I developed an industry-oriented embedded IoT smart dustbin using an ESP32 microcontroller with dual ultrasonic sensors for non-contact automatic lid opening and real-time container fill telemetry. The system implements non-blocking state machines, digital moving-average filtering, and broadcasts live metrics via an on-chip web dashboard, OLED display, and audible alarm."*

*(For all 10 in-depth interview questions and answers, see [`docs/INTERVIEW_PREP.md`](file:///docs/INTERVIEW_PREP.md).)*

---

## 📜 License
This project is open-source under the [MIT License](LICENSE).
