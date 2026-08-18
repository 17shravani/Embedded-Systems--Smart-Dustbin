# Embedded Systems Interview Preparation (10 Core Q&As)

### 1. Explain your Smart Dustbin project.
**Answer:**  
In this project, I developed an industry-oriented embedded IoT Smart Dustbin system using an **ESP32 microcontroller** (with backward compatibility for **Arduino UNO**). The system features **dual HC-SR04 ultrasonic sensors**: one mounted on the front exterior for non-contact hand proximity detection to automate lid opening via a **PWM-controlled servo motor**, and a second mounted inside the container lid facing downward to continuously monitor the waste fill level. The firmware implements non-blocking state machines, moving-average digital filtering, and a 3-tier alert mechanism using a **0.96" I2C OLED display, status LEDs, an active piezo buzzer**, and an **embedded HTTP web dashboard** that serves real-time JSON telemetry over local Wi-Fi.

---

### 2. What real-world industry problem does this project solve?
**Answer:**  
Traditional waste management relies on fixed collection schedules regardless of bin fill state, causing two major issues: overflowing unsanitary bins in public/commercial areas and inefficient, costly waste collection truck routes. This project introduces **touchless operation** (eliminating cross-contamination in hospitals, offices, and airports) and **telemetry-driven waste collection** (alerting sanitation teams only when bins cross the 85% threshold, cutting route costs and vehicle emissions by up to 80%).

---

### 3. Which hardware components and interfaces did you use?
**Answer:**  
- **Microcontroller:** ESP32 (Xtensa Dual-Core 32-bit MCU, 240MHz, built-in 802.11 b/g/n Wi-Fi).
- **Sensors:** 2x HC-SR04 Ultrasonic Transceivers (GPIO Trigger / Echo pulse duration capture).
- **Actuator:** SG90 / MG995 Micro Servo Motor (50Hz PWM signal on GPIO 13).
- **Display:** 0.96" SSD1306 OLED (I2C interface on SDA GPIO 21, SCL GPIO 22).
- **Alert Indicators:** 5mm Red & Green LEDs (with 220Ω current limiting resistors) and an Active Piezo Buzzer on GPIO 15.

---

### 4. How does the automatic lid opening mechanism work?
**Answer:**  
The microcontroller generates a $10\mu\text{s}$ trigger pulse to the front ultrasonic sensor every $150\text{ms}$. By timing the high pulse duration returned on the Echo pin using $d = (t \times 0.0343) / 2$, it detects objects within $15\text{ cm}$. When triggered, the servo rotates to $95^\circ$ (lid open) and records the timestamp using `millis()`. The lid remains open for a $3.5\text{s}$ hold window and only closes when the user removes their hand, preventing lid collisions while waste is deposited.

---

### 5. How do you detect bin fill level and calculate fill percentage?
**Answer:**  
The interior downward-facing ultrasonic sensor measures distance $D_{\text{measured}}$ from the top rim to the waste surface. With a known total bin height $H_{\text{total}} = 40\text{ cm}$ and sensor offset $D_{\text{offset}} = 2\text{ cm}$, the effective height is $H_{\text{eff}} = 38\text{ cm}$.  
$$\text{Fill \%} = \left(\frac{H_{\text{total}} - D_{\text{measured}}}{H_{\text{eff}}}\right) \times 100\%$$
A 5-sample moving average filter is applied to eliminate transient noise from falling trash.

---

### 6. What is the difference between active and passive buzzers? Why did you choose an active buzzer?
**Answer:**  
An **active buzzer** has an internal oscillating circuit, meaning it produces a fixed-frequency tone as soon as a simple DC high voltage is applied to its GPIO pin. A **passive buzzer** requires an external PWM frequency signal (e.g., via `tone()`) to vibrate its magnetic diaphragm. I selected an active buzzer because it simplifies firmware timing, requiring only digital logic high/low pulses without consuming hardware timer channels.

---

### 7. Why did you use non-blocking `millis()` instead of `delay()` in your firmware?
**Answer:**  
Using blocking `delay()` halts the CPU execution pipeline, preventing the microcontroller from servicing HTTP web server requests, polling the hand sensor, or animating the OLED display. By implementing timestamp-based delta checks with `millis()`, the system maintains a responsive cooperative multitasking loop where web clients, sensor acquisition, and PWM alerts operate concurrently with sub-millisecond latency.

---

### 8. How does the ESP32 Web Dashboard work?
**Answer:**  
The ESP32 runs an asynchronous lightweight HTTP server on port 80 in Access Point (AP) mode. It serves an HTML5/CSS3/JavaScript responsive web interface stored in flash memory. The web page polls the `/api/data` REST endpoint every $1000\text{ms}$ using `fetch()`, dynamically updating fill rate progress bars, sensor diagnostics, and lid status, and supports manual remote lid overrides via `/toggle_lid`.

---

### 9. What embedded challenges did you encounter and how did you resolve them?
**Answer:**  
1. **Ultrasonic Sensor Noise & Phantom Reflections:** Handled by applying a 5-point software moving average filter and enforcing a $25\text{ms}$ timeout on `pulseIn()`.
2. **Servo Motor In-Rush Current:** Servo actuation caused momentary $5\text{V}$ voltage dips that brownouted the ESP32. Resolved by adding a $220\mu\text{F}$ decoupling capacitor across the power rails and isolating the servo supply.
3. **Sensor Jitter on Lid Closure:** Prevented lid bounce by implementing a debounce timer and hysteresis band around the $15\text{cm}$ detection threshold.

---

### 10. How would you scale this system for an industrial Smart City deployment?
**Answer:**  
To scale across thousands of municipal bins:
1. Replace Wi-Fi with **LoRaWAN or NB-IoT** for ultra-long range (10km+) and battery life of 3–5 years on lithium-thionyl chloride batteries.
2. Integrate **ESP32 Deep Sleep modes** to wake up the internal sensor only once every 10 minutes.
3. Implement **MQTT protocol** with TLS encryption to publish telemetry to AWS IoT Core or Google Cloud Platform.
4. Integrate a **GPS module** and **Time-of-Flight (ToF) laser sensors (VL53L1X)** for mm-accuracy on dark and uneven waste surfaces.
