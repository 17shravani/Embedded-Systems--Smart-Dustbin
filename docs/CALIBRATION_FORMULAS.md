# Bin Level Calibration & Mathematical Formulas

## 1. Physics of Ultrasonic Distance Measurement

The HC-SR04 ultrasonic sensor calculates distance using the **Time-of-Flight (ToF)** principle. An ultrasonic transducer emits an 8-cycle sonic burst at $40\text{ kHz}$ upon receiving a $10\ \mu\text{s}$ high trigger pulse. The wave travels through air, strikes an obstacle, and bounces back to the receiver.

$$v_{\text{sound}} \approx 331.3 + (0.606 \times T)\ \text{m/s}$$

At standard room temperature ($T = 20^\circ\text{C}$):
$$v_{\text{sound}} \approx 343.4\ \text{m/s} = 0.03434\ \text{cm/}\mu\text{s}$$

Since the sound travels to the target and back (round-trip):
$$\text{Distance (cm)} = \frac{\text{Echo Pulse Duration }(\mu\text{s}) \times 0.03434}{2}$$

---

## 2. Waste Level & Fill Percentage Formulas

Let:
- $H_{\text{total}}$ = Physical height of dustbin from bottom to top rim ($40\text{ cm}$)
- $D_{\text{offset}}$ = Clearance distance between sensor mounting plane and maximum fill line ($2\text{ cm}$)
- $H_{\text{effective}} = H_{\text{total}} - D_{\text{offset}} = 40 - 2 = 38\text{ cm}$
- $D_{\text{measured}}$ = Instantaneous filtered distance measured from the sensor downward to the top surface of the waste.

### Mathematical Derivation:
1. **Current Waste Depth ($W_{\text{depth}}$):**
$$W_{\text{depth}} = H_{\text{total}} - D_{\text{measured}}$$

2. **Fill Percentage ($F_{\%}$):**
$$F_{\%} = \left( \frac{H_{\text{total}} - D_{\text{measured}}}{H_{\text{effective}}} \right) \times 100\%$$

3. **Constrained Boundary Function:**
$$F_{\%\text{ (clamped)}} = \max\left(0.0, \min\left(100.0, F_{\%}\right)\right)$$

---

## 3. Standard Calibration Lookup Table

| Target Condition | Measured Distance $D_{\text{measured}}$ | Waste Depth $W_{\text{depth}}$ | Calculated Fill $F_{\%}$ | System State | Hardware Alert Output |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Empty Bin** | $40.0\text{ cm}$ | $0.0\text{ cm}$ | **$0.0\%$** | Normal OK | Green LED Solid, Buzzer OFF |
| **25% Fill** | $30.5\text{ cm}$ | $9.5\text{ cm}$ | **$25.0\%$** | Normal OK | Green LED Solid, Buzzer OFF |
| **50% Fill** | $21.0\text{ cm}$ | $19.0\text{ cm}$ | **$50.0\%$** | Normal OK | Green LED Solid, Buzzer OFF |
| **70% Warning** | $13.4\text{ cm}$ | $26.6\text{ cm}$ | **$70.0\%$** | Warning | Green LED ON, Red LED Blinking |
| **85% Full** | $7.7\text{ cm}$ | $32.3\text{ cm}$ | **$85.0\%$** | Critical Full | Red LED Solid, Buzzer Pulsing |
| **100% Overflow**| $\le 2.0\text{ cm}$ | $38.0\text{ cm}$ | **$100.0\%$** | Critical Full | Red LED Solid, Buzzer Pulsing |

---

## 4. Digital Filtering: Moving Average Filter

To prevent false alarms caused by irregular waste heaps or momentary debris falling past the sensor, a 5-tap moving average filter is applied:

$$\bar{D}_k = \frac{1}{N} \sum_{i=0}^{N-1} D_{k-i}, \quad \text{where } N = 5$$
