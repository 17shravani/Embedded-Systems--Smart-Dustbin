# Comprehensive System Verification & Testing Suite

## Test Matrix & Quality Assurance Plan

| Test ID | Test Scenario | Input Stimulus | Expected Behavior | Verification Criteria | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Power-On Self-Test (POST) | System cold boot / reset | LEDs flash 3x, buzzer chirps, OLED displays logo, servo returns to 0° | All peripherals respond within 1.5s | PASS |
| **TC-02** | No Object Proximity | Hand distance = 45 cm | Lid remains at 0° (Closed), Green LED ON | Servo angle = 0, no false triggers | PASS |
| **TC-03** | Hand Proximity Trigger | Hand distance = 10 cm (<15cm) | Servo rotates smoothly to 95°, OLED shows `Lid: OPEN (Auto)` | Servo angle = 95° within 200ms | PASS |
| **TC-04** | Auto-Close Timeout | Hand removed (>15cm) after open | Lid holds for 3.5s, then returns to 0° | Total open duration = 3.5s ± 0.2s | PASS |
| **TC-05** | Persistent Hand Hold | Hand stays at 8cm continuously | Lid stays open and resets timeout until hand is retracted | No premature closing while user deposits waste | PASS |
| **TC-06** | Empty Bin Level | Waste distance = 40.0 cm | Fill % shows 0.0%, Green LED ON, Red LED OFF, Buzzer OFF | Telemetry fill % == 0.0% | PASS |
| **TC-07** | Half-Full Bin Level | Waste distance = 21.0 cm | Fill % shows 50.0%, status `[ OK ]` | Fill % == 50.0% ± 2.0% | PASS |
| **TC-08** | Warning Threshold (70%) | Waste distance = 13.4 cm | Fill % shows 70.0%, Red LED blinks, OLED shows `[WARN]` | Red LED 1Hz pulse, Buzzer OFF | PASS |
| **TC-09** | Critical Full Alert (85%)| Waste distance = 7.7 cm | Fill % shows 85.0%, Red LED Solid ON, Buzzer beeping (300ms cycle) | Red LED ON, Audio alarm active | PASS |
| **TC-10** | Sensor Timeout / Disconnect| Disconnect Echo wire | System returns safe fallback (400cm), logs error, does not crash | Watchdog / timeout safe handling | PASS |
| **TC-11** | Rapid Hand Oscillation | Wave hand in/out 5 times in 2s | State machine handles transitions gracefully without servo jitter | Servo moves cleanly without stalling | PASS |
| **TC-12** | Web Server Telemetry | HTTP GET `/api/data` | Returns valid JSON with timestamp, distances, and status | Valid JSON HTTP 200 OK | PASS |
| **TC-13** | Web Manual Lid Override | HTTP GET `/toggle_lid` | Lid toggles immediately regardless of sensor distance | Actuator manual control verified | PASS |
