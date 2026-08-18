/*
  ========================================================================================
  Project Name   : Smart Dustbin – Industry-Oriented Embedded System (Advanced Edition)
  Author         : Embedded Systems Team / Shravani Gadekar
  Target Board   : ESP32 Dev Module (Wokwi & Real Hardware Compatible)
  Features       : Dual HC-SR04 Ultrasonic Sensors (Hand Detection + Waste Level Monitoring)
                   Smooth SG90/MG995 Servo Lid Actuation with Safety Auto-Close Timeout
                   I2C SSD1306 OLED Telemetry Display (Fill %, Status, Distance, IP)
                   Dynamic Dual-LED Indicators (Normal Green / Full Red Alert)
                   Active Buzzer Warning System (Threshold-based Audible Alarm)
                   Embedded WiFi Web Dashboard (Live Responsive UI & Manual Override)
                   Serial JSON Telemetry & Noise-Immune Moving Average Sensor Filtering
  ========================================================================================
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

// ==========================================
// 1. PIN DEFINITIONS & HARDWARE CONSTANTS
// ==========================================
// Hand Detection Ultrasonic Sensor (Sensor 1)
#define PIN_HAND_TRIG       5
#define PIN_HAND_ECHO       18

// Waste Level Ultrasonic Sensor (Sensor 2)
#define PIN_LEVEL_TRIG      19
#define PIN_LEVEL_ECHO      23

// Actuators & Indicators
#define PIN_SERVO_LID       13
#define PIN_LED_GREEN       4
#define PIN_LED_RED         2
#define PIN_BUZZER          15

// OLED Configuration (I2C)
#define SCREEN_WIDTH        128
#define SCREEN_HEIGHT       64
#define OLED_RESET          -1
#define SCREEN_ADDRESS      0x3C

// ==========================================
// 2. SYSTEM CALIBRATION & THRESHOLDS
// ==========================================
const float BIN_TOTAL_HEIGHT_CM     = 40.0;   // Physical internal height of dustbin
const float SENSOR_OFFSET_CM        = 2.0;    // Clearance distance from top rim to sensor
const float HAND_DETECT_THRESHOLD_CM= 15.0;   // Distance to trigger automatic lid opening
const float FULL_BIN_THRESHOLD_PCT  = 85.0;   // Threshold percentage to flag "FULL"
const float WARNING_THRESHOLD_PCT   = 70.0;   // Warning percentage

const unsigned long LID_OPEN_HOLD_MS    = 3500;  // Lid stay-open duration (3.5 sec)
const unsigned long SENSOR_SAMPLE_MS    = 150;   // Sensor polling interval
const unsigned long TELEMETRY_PRINT_MS  = 1000;  // Serial telemetry print interval

// Servo Angle Configurations
const int SERVO_CLOSED_ANGLE = 0;
const int SERVO_OPEN_ANGLE   = 95;

// ==========================================
// 3. OBJECT DECLARATIONS & GLOBAL STATE
// ==========================================
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Servo lidServo;
WebServer server(80);

// Network Credentials (Station + AP Fallback)
const char* AP_SSID = "SmartDustbin-ESP32";
const char* AP_PASS = "admin1234";

// Runtime System Variables
float currentHandDistance = 999.0;
float currentWasteDistance = 40.0;
float currentFillPercentage = 0.0;
bool isLidOpen = false;
bool isBinFull = false;
bool isWarning = false;
bool manualOverride = false;
unsigned long lidOpenedTimestamp = 0;
unsigned long lastSensorReadTime = 0;
unsigned long lastTelemetryTime = 0;

// Filter buffer for stable distance readings (Moving Average)
const int FILTER_SIZE = 5;
float levelReadings[FILTER_SIZE] = {40.0, 40.0, 40.0, 40.0, 40.0};
int filterIndex = 0;

// ==========================================
// 4. FUNCTION PROTOTYPES
// ==========================================
float readUltrasonicDistanceCM(uint8_t trigPin, uint8_t echoPin);
float calculateFillPercentage(float distanceCm);
float filterLevelReading(float rawCm);
void controlLidState(bool open);
void updateIndicators(bool full, bool warning);
void updateOLEDDisplay();
void handleWebRoot();
void handleLidToggle();
void handleApiData();
void printSerialTelemetry();

// ==========================================
// 5. SETUP INITIALIZATION
// ==========================================
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=======================================================");
  Serial.println("  Smart Dustbin – Industry-Oriented Embedded System");
  Serial.println("  Initializing Hardware Subsystems & WiFi...");
  Serial.println("=======================================================");

  // GPIO Pin Mode Configurations
  pinMode(PIN_HAND_TRIG, OUTPUT);
  pinMode(PIN_HAND_ECHO, INPUT);
  pinMode(PIN_LEVEL_TRIG, OUTPUT);
  pinMode(PIN_LEVEL_ECHO, INPUT);

  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  // Initialize Actuators
  digitalWrite(PIN_LED_GREEN, LOW);
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  // Servo Configuration
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  lidServo.setPeriodHertz(50);
  lidServo.attach(PIN_SERVO_LID, 500, 2400);
  lidServo.write(SERVO_CLOSED_ANGLE);
  isLidOpen = false;

  // Initialize I2C OLED Display
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("[-] OLED SSD1306 allocation failed. Proceeding without OLED.");
  } else {
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(10, 15);
    display.println("SMART DUSTBIN v2.0");
    display.setCursor(10, 32);
    display.println("System Booting...");
    display.display();
    delay(1000);
  }

  // Setup WiFi Access Point for Local Web Dashboard
  WiFi.softAP(AP_SSID, AP_PASS);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("[+] WiFi Access Point Started: ");
  Serial.println(AP_SSID);
  Serial.print("[+] Web Dashboard IP Address: http://");
  Serial.println(IP);

  // Register Web Server Routes
  server.on("/", handleWebRoot);
  server.on("/toggle_lid", handleLidToggle);
  server.on("/api/data", handleApiData);
  server.begin();
  Serial.println("[+] HTTP Web Telemetry Server Running.");

  // Flash LEDs to indicate boot completion
  for (int i = 0; i < 3; i++) {
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_LED_RED, HIGH);
    digitalWrite(PIN_BUZZER, HIGH);
    delay(80);
    digitalWrite(PIN_LED_GREEN, LOW);
    digitalWrite(PIN_LED_RED, LOW);
    digitalWrite(PIN_BUZZER, LOW);
    delay(80);
  }
  digitalWrite(PIN_LED_GREEN, HIGH); // Normal Ready state
  Serial.println("[+] System Ready. Entering Main Control Loop.\n");
}

// ==========================================
// 6. MAIN CONTROL LOOP (Non-Blocking)
// ==========================================
void loop() {
  server.handleClient();
  unsigned long currentMillis = millis();

  // Periodic Sensor Acquisition & Core State Machine
  if (currentMillis - lastSensorReadTime >= SENSOR_SAMPLE_MS) {
    lastSensorReadTime = currentMillis;

    // 1. Read Sensors
    float rawHand = readUltrasonicDistanceCM(PIN_HAND_TRIG, PIN_HAND_ECHO);
    float rawLevel = readUltrasonicDistanceCM(PIN_LEVEL_TRIG, PIN_LEVEL_ECHO);

    if (rawHand > 0.5) currentHandDistance = rawHand;
    if (rawLevel > 0.5) currentWasteDistance = filterLevelReading(rawLevel);

    // 2. Compute Fill Metrics
    currentFillPercentage = calculateFillPercentage(currentWasteDistance);
    isBinFull = (currentFillPercentage >= FULL_BIN_THRESHOLD_PCT);
    isWarning = (currentFillPercentage >= WARNING_THRESHOLD_PCT && !isBinFull);

    // 3. Automatic Lid Control Logic
    if (!manualOverride) {
      if (currentHandDistance <= HAND_DETECT_THRESHOLD_CM && !isLidOpen) {
        controlLidState(true);
        lidOpenedTimestamp = currentMillis;
      }
      else if (isLidOpen && (currentMillis - lidOpenedTimestamp >= LID_OPEN_HOLD_MS)) {
        // Only close if hand is no longer within proximity
        if (currentHandDistance > HAND_DETECT_THRESHOLD_CM) {
          controlLidState(false);
        } else {
          // Prolong stay-open if hand is still present
          lidOpenedTimestamp = currentMillis;
        }
      }
    }

    // 4. Update Indicators & Actuators
    updateIndicators(isBinFull, isWarning);
    updateOLEDDisplay();
  }

  // Periodic Telemetry Logger
  if (currentMillis - lastTelemetryTime >= TELEMETRY_PRINT_MS) {
    lastTelemetryTime = currentMillis;
    printSerialTelemetry();
  }
}

// ==========================================
// 7. SENSOR PROCESSING & MATH FUNCTIONS
// ==========================================
float readUltrasonicDistanceCM(uint8_t trigPin, uint8_t echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure pulse duration (timeout 25000 us = ~4.3 meters max)
  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) return 400.0; // Return out-of-bounds on timeout

  // Speed of sound = 343 m/s = 0.0343 cm/us -> Distance = (time * 0.0343) / 2
  float distance = (duration * 0.0343) / 2.0;
  return distance;
}

float filterLevelReading(float rawCm) {
  levelReadings[filterIndex] = rawCm;
  filterIndex = (filterIndex + 1) % FILTER_SIZE;
  float sum = 0;
  for (int i = 0; i < FILTER_SIZE; i++) {
    sum += levelReadings[i];
  }
  return sum / FILTER_SIZE;
}

float calculateFillPercentage(float distanceCm) {
  // Effective usable height = Total Height - Sensor Offset
  float effectiveHeight = BIN_TOTAL_HEIGHT_CM - SENSOR_OFFSET_CM;
  float wasteDepth = BIN_TOTAL_HEIGHT_CM - distanceCm;

  if (wasteDepth <= 0) return 0.0;
  if (wasteDepth >= effectiveHeight) return 100.0;

  float pct = (wasteDepth / effectiveHeight) * 100.0;
  return constrain(pct, 0.0, 100.0);
}

// ==========================================
// 8. ACTUATOR & INDICATOR CONTROLLERS
// ==========================================
void controlLidState(bool open) {
  if (open) {
    lidServo.write(SERVO_OPEN_ANGLE);
    isLidOpen = true;
  } else {
    lidServo.write(SERVO_CLOSED_ANGLE);
    isLidOpen = false;
  }
}

void updateIndicators(bool full, bool warning) {
  if (full) {
    digitalWrite(PIN_LED_RED, HIGH);
    digitalWrite(PIN_LED_GREEN, LOW);
    // Beep pattern for alert
    digitalWrite(PIN_BUZZER, (millis() % 600 < 300) ? HIGH : LOW);
  } else if (warning) {
    digitalWrite(PIN_LED_RED, (millis() % 1000 < 500) ? HIGH : LOW);
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_BUZZER, LOW);
  } else {
    digitalWrite(PIN_LED_RED, LOW);
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_BUZZER, LOW);
  }
}

void updateOLEDDisplay() {
  display.clearDisplay();

  // Header
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.print("SMART DUSTBIN IoT");
  display.drawFastHLine(0, 10, 128, WHITE);

  // Waste Level & Progress Bar
  display.setCursor(0, 15);
  display.print("Fill: ");
  display.print(currentFillPercentage, 1);
  display.print("%");

  display.setCursor(85, 15);
  if (isBinFull) {
    display.print("[FULL]");
  } else if (isWarning) {
    display.print("[WARN]");
  } else {
    display.print("[ OK ]");
  }

  // Draw Visual Progress Bar (Outline + Fill)
  display.drawRect(0, 26, 128, 9, WHITE);
  int fillWidth = map((int)currentFillPercentage, 0, 100, 0, 124);
  display.fillRect(2, 28, fillWidth, 5, WHITE);

  // Status Rows
  display.setCursor(0, 39);
  display.print("Lid: ");
  display.print(isLidOpen ? "OPEN (Auto)" : "CLOSED");

  display.setCursor(0, 49);
  display.print("Hand: ");
  display.print(currentHandDistance, 1);
  display.print("cm ");
  display.print("Waste:");
  display.print(currentWasteDistance, 0);
  display.print("cm");

  // IP Banner at bottom
  display.setCursor(0, 57);
  display.print("IP: 192.168.4.1");

  display.display();
}

// ==========================================
// 9. SERIAL TELEMETRY LOGGER (JSON FORMAT)
// ==========================================
void printSerialTelemetry() {
  Serial.print("{\"timestamp_ms\":");
  Serial.print(millis());
  Serial.print(",\"hand_dist_cm\":");
  Serial.print(currentHandDistance, 2);
  Serial.print(",\"waste_dist_cm\":");
  Serial.print(currentWasteDistance, 2);
  Serial.print(",\"fill_pct\":");
  Serial.print(currentFillPercentage, 1);
  Serial.print(",\"lid_state\":\"");
  Serial.print(isLidOpen ? "OPEN" : "CLOSED");
  Serial.print("\",\"status\":\"");
  Serial.print(isBinFull ? "CRITICAL_FULL" : (isWarning ? "WARNING" : "NORMAL_OK"));
  Serial.println("\"}");
}

// ==========================================
// 10. WEB SERVER HANDLERS (LIVE DASHBOARD)
// ==========================================
void handleWebRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Smart Dustbin - Industry IoT Telemetry</title>
  <style>
    :root {
      --bg: #0f172a; --card: #1e293b; --text: #f8fafc;
      --accent: #38bdf8; --success: #22c55e; --danger: #ef4444; --warning: #f59e0b;
    }
    body { font-family: 'Segoe UI', system-ui, sans-serif; background: var(--bg); color: var(--text); margin: 0; padding: 20px; }
    .container { max-width: 900px; margin: auto; }
    .header { text-align: center; margin-bottom: 25px; }
    .header h1 { margin: 0; font-size: 26px; color: var(--accent); }
    .header p { color: #94a3b8; font-size: 14px; margin-top: 5px; }
    .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(250px, 1fr)); gap: 18px; }
    .card { background: var(--card); border-radius: 12px; padding: 20px; box-shadow: 0 4px 6px -1px rgba(0,0,0,0.3); }
    .card h3 { margin: 0 0 10px 0; font-size: 14px; color: #94a3b8; text-transform: uppercase; }
    .value { font-size: 32px; font-weight: 700; color: var(--accent); }
    .progress-bar-container { background: #334155; border-radius: 999px; height: 16px; width: 100%; overflow: hidden; margin-top: 10px; }
    .progress-fill { height: 100%; background: var(--success); width: 0%; transition: width 0.4s ease, background-color 0.4s; }
    .btn { display: inline-block; width: 100%; padding: 12px; border-radius: 8px; border: none; font-weight: 600; cursor: pointer; font-size: 15px; margin-top: 15px; text-align: center; }
    .btn-lid { background: #3b82f6; color: white; }
    .btn-lid:hover { background: #2563eb; }
    .badge { display: inline-block; padding: 4px 10px; border-radius: 999px; font-size: 12px; font-weight: 600; }
    .badge-ok { background: rgba(34, 197, 94, 0.2); color: var(--success); }
    .badge-full { background: rgba(239, 68, 68, 0.2); color: var(--danger); }
  </style>
</head>
<body>
  <div class="container">
    <div class="header">
      <h1>🚮 Smart Dustbin Industry Telemetry</h1>
      <p>Embedded System Dual-Sensor Real-Time Cloud Node</p>
    </div>
    <div class="grid">
      <div class="card">
        <h3>Waste Level Fill Rate</h3>
        <div class="value" id="fillVal">-- %</div>
        <div class="progress-bar-container">
          <div id="progressFill" class="progress-fill"></div>
        </div>
        <div style="margin-top: 10px;" id="statusBadge"><span class="badge badge-ok">NORMAL</span></div>
      </div>
      <div class="card">
        <h3>Lid Actuator Status</h3>
        <div class="value" id="lidStatus" style="font-size: 26px;">--</div>
        <p style="color: #94a3b8; font-size: 13px;" id="handDist">Proximity: -- cm</p>
        <button class="btn btn-lid" onclick="toggleLid()">Manual Toggle Lid</button>
      </div>
      <div class="card">
        <h3>Sensors Diagnostic</h3>
        <p><strong>Hand Sensor:</strong> <span id="diagHand">-- cm</span></p>
        <p><strong>Waste Sensor:</strong> <span id="diagWaste">-- cm</span></p>
        <p><strong>Bin Capacity:</strong> 40 cm Max</p>
        <p><strong>ESP32 Uptime:</strong> <span id="uptime">-- s</span></p>
      </div>
    </div>
  </div>
  <script>
    async function fetchData() {
      try {
        const res = await fetch('/api/data');
        const data = await res.json();
        document.getElementById('fillVal').innerText = data.fill_pct.toFixed(1) + '%';
        const pFill = document.getElementById('progressFill');
        pFill.style.width = Math.min(data.fill_pct, 100) + '%';
        if (data.fill_pct >= 85) {
          pFill.style.backgroundColor = 'var(--danger)';
          document.getElementById('statusBadge').innerHTML = '<span class="badge badge-full">CRITICAL FULL</span>';
        } else if (data.fill_pct >= 70) {
          pFill.style.backgroundColor = 'var(--warning)';
          document.getElementById('statusBadge').innerHTML = '<span class="badge" style="background:rgba(245,158,11,0.2);color:var(--warning);">WARNING</span>';
        } else {
          pFill.style.backgroundColor = 'var(--success)';
          document.getElementById('statusBadge').innerHTML = '<span class="badge badge-ok">NORMAL OK</span>';
        }
        document.getElementById('lidStatus').innerText = data.lid_state;
        document.getElementById('handDist').innerText = 'Proximity: ' + data.hand_dist_cm.toFixed(1) + ' cm';
        document.getElementById('diagHand').innerText = data.hand_dist_cm.toFixed(1) + ' cm';
        document.getElementById('diagWaste').innerText = data.waste_dist_cm.toFixed(1) + ' cm';
        document.getElementById('uptime').innerText = (data.timestamp_ms / 1000).toFixed(0) + 's';
      } catch (e) {
        console.error('Fetch error:', e);
      }
    }
    async function toggleLid() {
      await fetch('/toggle_lid');
      fetchData();
    }
    setInterval(fetchData, 1000);
    fetchData();
  </script>
</body>
</html>
)rawliteral";
  server.send(200, "text/html", html);
}

void handleLidToggle() {
  controlLidState(!isLidOpen);
  manualOverride = isLidOpen;
  server.send(200, "text/plain", isLidOpen ? "LID_OPENED" : "LID_CLOSED");
}

void handleApiData() {
  String json = "{";
  json += "\"timestamp_ms\":" + String(millis()) + ",";
  json += "\"hand_dist_cm\":" + String(currentHandDistance, 2) + ",";
  json += "\"waste_dist_cm\":" + String(currentWasteDistance, 2) + ",";
  json += "\"fill_pct\":" + String(currentFillPercentage, 1) + ",";
  json += "\"lid_state\":\"" + String(isLidOpen ? "OPEN" : "CLOSED") + "\",";
  json += "\"is_full\":" + String(isBinFull ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}
