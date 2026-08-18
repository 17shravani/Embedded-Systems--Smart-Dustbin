# Screenshots & Proof of Work Checklist

To build the highest-rated GitHub repository and course submission, capture and save the following screenshots in the `screenshots/` directory:

| # | Screenshot Filename | Description / What to Capture | Source / Tool |
| :- | :--- | :--- | :--- |
| 1 | `01_wokwi_circuit_overview.png` | Complete Wokwi simulation circuit showing ESP32, 2x HC-SR04, Servo, OLED, LEDs, Buzzer | Wokwi Simulator |
| 2 | `02_lid_closed_standby.png` | Standby state: Hand distance = 40cm, Servo at 0°, Green LED ON | Wokwi Simulator |
| 3 | `03_hand_detected_lid_open.png` | Hand detected: Hand distance = 10cm, Servo at 95°, OLED displaying `Lid: OPEN (Auto)` | Wokwi Simulator |
| 4 | `04_oled_telemetry_normal.png` | Close-up of SSD1306 OLED screen showing progress bar at 25% | Wokwi OLED Zoom |
| 5 | `05_waste_level_warning.png` | Waste distance at 13.4cm (70% fill), OLED shows `[WARN]`, Red LED blinking | Wokwi Simulator |
| 6 | `06_waste_level_full_alert.png` | Waste distance at 7.7cm (85% fill), OLED shows `[FULL]`, Red LED solid ON, Buzzer active | Wokwi Simulator |
| 7 | `07_web_dashboard_live.png` | Browser view of HTTP Web Dashboard (`http://192.168.4.1`) showing fill rate gauge & metrics | Web Browser |
| 8 | `08_web_dashboard_manual_lid.png`| Web dashboard showing manual lid toggle trigger in action | Web Browser |
| 9 | `09_serial_monitor_json.png` | Arduino IDE / Wokwi Serial Monitor showing JSON telemetry stream at 115200 baud | Serial Console |
| 10 | `10_github_repository_preview.png` | GitHub repository front page with README and badges | GitHub Web UI |
