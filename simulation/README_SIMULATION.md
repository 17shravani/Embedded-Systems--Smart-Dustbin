# Virtual Simulation Guide (Wokwi & Tinkercad)

This project can be tested and evaluated in a virtual simulation environment without physical hardware.

---

## 1. Running on Wokwi (Recommended)

1. Open [Wokwi.com](https://wokwi.com/).
2. Select **ESP32** project template.
3. Click on `diagram.json` in Wokwi and paste the contents of `simulation/diagram.json`.
4. Paste the complete code from `arduino_code/SmartDustbin_ESP32_Advanced/SmartDustbin_ESP32_Advanced.ino` into `sketch.ino`.
5. In Wokwi `Library Manager`, add:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
   - `ESP32Servo`
6. Click the green **Start Simulation** button (▶).

### Testing Interactive Behaviors in Simulation:
- **Hand Proximity Test:** Click on the `ultrasonic_hand` sensor. Drag the distance slider below `15 cm`.
  - *Observation:* The Servo motor rotates to 95° (Lid Opens). The OLED displays `Lid: OPEN (Auto)`.
  - After 3.5 seconds with hand removed (>15 cm), the Servo returns to 0° (Lid Closes).
- **Waste Level Progression:** Click on the `ultrasonic_level` sensor.
  - Set distance to `35 cm` (Fill ~12%): Green LED is ON, Red LED is OFF, Status: `[ OK ]`.
  - Set distance to `10 cm` (Fill ~75%): Green LED ON, Red LED Blinking, Status: `[WARN]`.
  - Set distance to `4 cm` (Fill ~90%): Green LED OFF, Red LED ON, Buzzer Beeping, Status: `[FULL]`.

---

## 2. Running on Tinkercad Circuits (Arduino UNO Edition)

1. Navigate to [Tinkercad Circuits](https://www.tinkercad.com/).
2. Create a new circuit with:
   - 1x Arduino UNO R3
   - 2x HC-SR04 Ultrasonic Sensors
   - 1x Micro Servo 9g
   - 1x Piezo Buzzer
   - 1x Green LED & 1x Red LED (with 220Ω resistors)
3. Paste `arduino_code/SmartDustbin_Arduino_Uno/SmartDustbin_Arduino_Uno.ino` into the Code Editor.
4. Click **Start Simulation** and adjust sensor target distances to test lid opening and full-bin alarms.
