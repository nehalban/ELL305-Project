

> [!info] Experiment
> **Topic:** Arduino-Based Temperature Controller  
> **Sensors:** DHT22 Temperature Sensor  
> **Display:** 16×2 LCD  
> **Control:** Bang-Bang (On-Off) Control  
> **Simulation:** SimulIDE

---

## 1. Objective

The objective of this experiment is to design and simulate an **Arduino-based automatic temperature controller** using a DHT22 temperature sensor and a 16×2 LCD.

The system continuously measures the ambient temperature and compares it against predefined temperature thresholds:

- **Above 35 °C:** Cooling is activated using a DC fan and cooling LED.
- **Below 20 °C:** Heating is activated using a resistive heater.
- **Between 20 °C and 35 °C:** Both heating and cooling remain switched off.
- **Push button pressed:** All actuators are immediately switched off and the system enters manual override mode.

The experiment also demonstrates sensor interfacing, actuator control using MOSFETs, LCD-based status monitoring, and the limitations of basic on-off temperature control.

---

## 2. Components and Software

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 1 | Main controller |
| DHT22 | 1 | Temperature measurement |
| 16×2 LCD | 1 | Temperature and status display |
| Push button | 1 | Manual override / kill switch |
| DC motor / fan | 1 | Cooling actuator |
| N-MOSFET | 2 | Switching the fan and heater |
| Cooling LED | 1 | Cooling status indication |
| Heater resistor | 1 | Heating actuator |
| 220 Ω resistor | 2 | Current limiting / gate resistance |
| 440 Ω resistor | 1 | Fan MOSFET gate resistance |
| Flyback diode | 1 | Motor transient protection |
| SimulIDE | — | Circuit simulation |

---

## 3. System Overview

The system consists of five main subsystems:

1. **Temperature sensing** — The DHT22 measures the ambient temperature.
2. **Control** — The Arduino processes the temperature reading and determines the required actuator state.
3. **Display** — The 16×2 LCD displays the current temperature and system status.
4. **Cooling** — A DC fan is switched through an N-MOSFET when the temperature exceeds the upper threshold.
5. **Heating** — A resistive heater is switched through a second N-MOSFET when the temperature falls below the lower threshold.

A push button provides a manual override. When pressed, the Arduino forces all actuator outputs LOW.

---

## 4. System Logic

The controller uses a three-state bang-bang control strategy.

Let the measured temperature be $T$.

$$
\text{State}(T)=
\begin{cases}
\text{HEATING}, & T < 20^\circ\mathrm{C}\\
\text{NORMAL}, & 20^\circ\mathrm{C} \leq T \leq 35^\circ\mathrm{C}\\
\text{COOLING}, & T > 35^\circ\mathrm{C}
\end{cases}
$$

The resulting actuator behavior is:

| Temperature condition | Fan | Heater | Cooling LED | LCD Status |
|---|---|---|---|---|
| $T < 20$ °C | OFF | ON | OFF | HEATING |
| $20 \leq T \leq 35$ °C | OFF | OFF | OFF | NORMAL |
| $T > 35$ °C | ON | OFF | ON | COOLING |

This creates an **inactive deadband** between 20 °C and 35 °C in which neither actuator is active.

---

## 5. Circuit Diagram

The following schematic represents the functional circuit used in the simulation.

### TikZJax / CircuitikZ

```tikz
\usepackage{circuitikz}

\begin{document}

\begin{circuitikz}[
    american,
    scale=0.72,
    transform shape,
    >=stealth
]

% ============================================================
% ARDUINO
% ============================================================

\node[
    draw,
    very thick,
    rounded corners,
    minimum width=3.8cm,
    minimum height=8cm,
    align=center
] (arduino) at (0,0)
{\Large\textbf{Arduino Uno}\\[3mm]
\small
Temperature Controller\\
\\
DHT22: D7\\
LCD: D2--D5, D11--D12\\
Kill Switch: D8\\
Heater: D6\\
Fan: D9\\
Cooling LED: D10};

% ============================================================
% DHT22
% ============================================================

\node[
    draw,
    thick,
    rounded corners,
    minimum width=2.8cm,
    minimum height=1.5cm,
    align=center
] (dht) at (-6,3.2)
{\textbf{DHT22}\\Temperature Sensor};

\draw[->, thick]
    (dht.east)
    -- (-3.0,3.2)
    -- (arduino.west |- 0,2.6);

\node[above] at (-4.5,3.2) {\small D7};

% ============================================================
% PUSH BUTTON
% ============================================================

\node[push button] (button) at (-6,0.5) {};

\node[left=2mm of button] {\textbf{Kill Switch}};

\draw
    (button.north)
    -- (-6,1.5)
    node[vcc] {5V};

\draw[->, thick]
    (button.east)
    -- (-3.0,0.5)
    -- (arduino.west |- 0,-0.5);

\node[above] at (-4.5,0.5) {\small D8};

% ============================================================
% LCD
% ============================================================

\node[
    draw,
    thick,
    minimum width=3.2cm,
    minimum height=2.3cm,
    align=center
] (lcd) at (-6,-3.0)
{\textbf{16$\times$2 LCD}\\
RS, E, D4--D7\\
RW $\rightarrow$ GND};

\draw[->, thick]
    (lcd.east)
    -- (-3.0,-3.0)
    -- (arduino.west |- 0,-2.0);

\node[above] at (-4.5,-3.0) {\small D12, D11, D5--D2};

\draw
    (lcd.south)
    -- (-6,-4.4)
    node[ground] {};

% ============================================================
% FAN MOSFET
% ============================================================

\node[nigfete] (fanmos) at (5,3.2) {};

\node[right=2mm of fanmos] {\textbf{N-MOSFET}};

\draw
    (arduino.east |- 0,1.8)
    -- (1.8,1.8)
    to[R, l=$440\,\Omega$] (3.5,1.8)
    -- (fanmos.G);

\node[above] at (2.6,1.8) {\small D9};

\draw
    (fanmos.S)
    -- ++(0,-1.0)
    node[ground] {};

% Fan
\draw
    (fanmos.D)
    -- (5,4.2)
    to[motor, l=DC Fan] (5,5.8)
    node[vcc] {5V};

% Flyback diode
\draw
    (5,5.8)
    -- (6.7,5.8)
    to[D, l=Flyback] (6.7,4.2)
    -- (fanmos.D);

% ============================================================
% COOLING LED
% ============================================================

\draw
    (arduino.east |- 0,0.8)
    -- (3.0,0.8)
    to[R, l=$220\,\Omega$] (4.4,0.8)
    to[led, l=Cooling LED] (4.4,-0.8)
    node[ground] {};

\node[above] at (2.2,0.8) {\small D10};

% ============================================================
% HEATER MOSFET
% ============================================================

\node[nigfete] (heatmos) at (5,-2.5) {};

\node[right=2mm of heatmos] {\textbf{N-MOSFET}};

\draw
    (arduino.east |- 0,-1.0)
    -- (1.8,-1.0)
    to[R, l=$220\,\Omega$] (3.5,-1.0)
    -- (heatmos.G);

\node[above] at (2.6,-1.0) {\small D6};

\draw
    (heatmos.S)
    -- ++(0,-1.0)
    node[ground] {};

% Heater
\draw
    (heatmos.D)
    -- (5,-1.0)
    to[R, l=$100\,\Omega$ Heater] (5,0.5)
    node[vcc] {5V};

% ============================================================
% COMMON GROUND
% ============================================================

\draw
    (arduino.south)
    -- (0,-4.5)
    node[ground] {};

\end{circuitikz}

\end{document}
```

---

## 6. Pin Configuration

The Arduino pin assignments used in the experiment are shown below.

| Arduino Pin | Connected Component | Function |
|---|---|---|
| D2 | LCD D7 | LCD data |
| D3 | LCD D6 | LCD data |
| D4 | LCD D5 | LCD data |
| D5 | LCD D4 | LCD data |
| D6 | Heater MOSFET | Heater control |
| D7 | DHT22 | Temperature data |
| D8 | Push button | Manual override |
| D9 | Fan MOSFET | Fan control |
| D10 | Cooling LED | Cooling indication |
| D11 | LCD E | LCD enable |
| D12 | LCD RS | LCD register select |

The LCD operates in 4-bit mode using D2–D5 for data and D11–D12 for control.

---

## 7. Firmware

The Arduino firmware implements the sensor reading, LCD update, manual override, and bang-bang control logic.

```cpp
#include <LiquidCrystal.h>
#include <DHT.h>

// --- Pin Definitions ---
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int heaterPin = 6;
const int tempSensorPin = 7;
const int buttonPin = 8;
const int dcFanPin = 9;
const int coolingLedPin = 10;

// --- Thresholds ---
const float highTempLimit = 35.0;
const float lowTempLimit = 20.0;

#define DHTTYPE DHT22
DHT dht(tempSensorPin, DHTTYPE);

void setup() {
    pinMode(heaterPin, OUTPUT);
    pinMode(dcFanPin, OUTPUT);
    pinMode(coolingLedPin, OUTPUT);
    pinMode(buttonPin, INPUT);

    lcd.begin(16, 2);
    dht.begin();

    lcd.print("System Ready");
    delay(2000);
    lcd.clear();
}

void loop() {

    // 1. Manual Override / Kill Switch
    if (digitalRead(buttonPin) == HIGH) {
        digitalWrite(heaterPin, LOW);
        digitalWrite(dcFanPin, LOW);
        digitalWrite(coolingLedPin, LOW);

        lcd.setCursor(0, 0);
        lcd.print("System OFF      ");

        lcd.setCursor(0, 1);
        lcd.print("Override Active ");

        return;
    }

    // 2. Sensor Polling
    float t = dht.readTemperature();

    if (isnan(t)) {
        lcd.setCursor(0, 0);
        lcd.print("Sensor Error!   ");
        return;
    }

    // 3. Display Temperature
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(t, 1);
    lcd.print(" C  ");

    // 4. Bang-Bang Control
    if (t > highTempLimit) {

        digitalWrite(coolingLedPin, HIGH);
        digitalWrite(dcFanPin, HIGH);
        digitalWrite(heaterPin, LOW);

        lcd.setCursor(0, 1);
        lcd.print("Status: COOLING ");

    } else if (t < lowTempLimit) {

        digitalWrite(coolingLedPin, LOW);
        digitalWrite(dcFanPin, LOW);
        digitalWrite(heaterPin, HIGH);

        lcd.setCursor(0, 1);
        lcd.print("Status: HEATING ");

    } else {

        digitalWrite(coolingLedPin, LOW);
        digitalWrite(dcFanPin, LOW);
        digitalWrite(heaterPin, LOW);

        lcd.setCursor(0, 1);
        lcd.print("Status: NORMAL  ");
    }

    delay(1000);
}
```

---

## 8. Control Algorithm

The complete control sequence is:

1. Initialize the LCD and DHT22.
2. Check the manual override button.
3. If the button is pressed:
   - Turn OFF the heater.
   - Turn OFF the fan.
   - Turn OFF the cooling LED.
   - Display `System OFF`.
4. Otherwise, read the temperature from the DHT22.
5. If the sensor reading is invalid, display `Sensor Error!`.
6. If the temperature is greater than 35 °C:
   - Turn ON the fan.
   - Turn ON the cooling LED.
   - Turn OFF the heater.
   - Display `Status: COOLING`.
7. If the temperature is less than 20 °C:
   - Turn ON the heater.
   - Turn OFF the fan.
   - Turn OFF the cooling LED.
   - Display `Status: HEATING`.
8. Otherwise:
   - Turn OFF all actuators.
   - Display `Status: NORMAL`.
9. Wait for one second and repeat.

---

## 9. Simulation Results

The circuit was simulated in **SimulIDE** for three different temperature conditions.

### 9.1 Low Temperature — Heating State

For a temperature below the lower threshold, for example:

$$
T = 15^\circ\mathrm{C}
$$

the condition

$$
T < 20^\circ\mathrm{C}
$$

is satisfied.

Therefore, the heater is activated while the fan and cooling LED remain OFF.

**Expected LCD output:**

```text
Temp: 15.0 C
Status: HEATING
```

**Simulation:**

> [!example] Insert simulation screenshot
> Replace this callout with your SimulIDE screenshot.
>
> `![[heating-state.png]]`

---

### 9.2 Normal Operating State

At the simulated temperature:

$$
T = 21.5^\circ\mathrm{C}
$$

we have

$$
20^\circ\mathrm{C} < 21.5^\circ\mathrm{C} < 35^\circ\mathrm{C}.
$$

Therefore, neither heating nor cooling is required.

**Expected LCD output:**

```text
Temp: 21.5 C
Status: NORMAL
```

Both the fan and heater remain OFF.

**Simulation:**

> [!example] Insert simulation screenshot
> Replace this callout with your SimulIDE screenshot.
>
> `![[normal-state.png]]`

---

### 9.3 High Temperature — Cooling State

For a temperature above the upper threshold, for example:

$$
T = 40^\circ\mathrm{C}
$$

the condition

$$
T > 35^\circ\mathrm{C}
$$

is satisfied.

Therefore, the DC fan and cooling LED are activated while the heater remains OFF.

**Expected LCD output:**

```text
Temp: 40.0 C
Status: COOLING
```

**Simulation:**

> [!example] Insert simulation screenshot
> Replace this callout with your SimulIDE screenshot.
>
> `![[cooling-state.png]]`

---

## 10. Summary of Simulation Results

| Temperature | System State | Fan | Heater | Cooling LED |
|---:|---|---|---|---|
| 15 °C | HEATING | OFF | ON | OFF |
| 21.5 °C | NORMAL | OFF | OFF | OFF |
| 40 °C | COOLING | ON | OFF | ON |

The three simulations verify that the controller transitions between the expected operating states according to the programmed temperature thresholds.

---

## 11. Discussion

The simulation demonstrates successful implementation of a basic automatic temperature-control system.

The DHT22 provides the temperature measurement, which is processed by the Arduino. The LCD provides immediate feedback about both the measured temperature and the current operating state.

The two-threshold design provides a large inactive region between 20 °C and 35 °C. This is useful because the controller does not attempt to heat or cool the system unnecessarily when the temperature is within the desired operating range.

The MOSFETs allow the Arduino's low-power digital outputs to control the fan and heater circuits. In particular, the fan circuit incorporates a flyback diode to protect the switching circuitry against voltage transients generated by the inductive motor when it is switched off.

The manual override provides an additional safety mechanism. When activated, all controlled outputs are forced LOW regardless of the measured temperature.

---

## 12. Limitations of Bang-Bang Control

The controller uses a basic on-off control strategy. Consequently, the actuators have only two states:

$$
u \in \{0,1\}.
$$

The system cannot gradually adjust the amount of heating or cooling according to how far the measured temperature is from the desired temperature.

Real thermal systems also exhibit **thermal inertia**. When the heater or fan is activated, the temperature does not immediately respond. As a result, the temperature may continue changing even after the threshold has been crossed.

This can lead to temperature oscillations around the desired operating region.

The DHT22 also has finite measurement accuracy and response time, which further limits the precision of the controller.

---

## 13. Possible Improvements

### 13.1 PID Control

A more precise implementation could replace the bang-bang controller with a PID controller.

For a desired temperature $T_{\mathrm{set}}$, the error is

$$
e(t)=T_{\mathrm{set}}-T(t).
$$

The PID control signal is

$$
u(t)
=
K_Pe(t)
+
K_I\int_0^t e(\tau)\,d\tau
+
K_D\frac{de(t)}{dt}.
$$

The proportional term responds to the current error, the integral term compensates for accumulated steady-state error, and the derivative term responds to the rate of temperature change.

With suitable power electronics, the resulting control signal can be mapped to PWM, allowing the heater or cooling actuator to operate at different power levels.

### 13.2 Other Improvements

Other possible improvements include:

- Introducing explicit hysteresis around the switching thresholds.
- Using a hardware interrupt for the emergency switch.
- Reducing unnecessary sensor polling.
- Using a dedicated motor driver or appropriately rated MOSFET.
- Providing separate power supplies for higher-current actuators.
- Recording temperature measurements for subsequent analysis.
- Adding a fault state for sensor disconnection or invalid readings.

---

## 14. Conclusion

An Arduino-based automatic temperature controller was successfully designed and simulated using a DHT22 temperature sensor, a 16×2 LCD, a manual override switch, a DC cooling fan, and a resistive heater.

The controller uses two temperature thresholds:

- **Below 20 °C:** Heating is activated.
- **20–35 °C:** The system remains in the NORMAL state.
- **Above 35 °C:** Cooling is activated.

The three simulation cases verify the expected behavior of the control algorithm. At 15 °C the system enters the heating state, at 21.5 °C it remains normal with all actuators inactive, and at 40 °C it enters the cooling state.

The experiment demonstrates the practical principles of digital sensor interfacing, threshold-based control, actuator switching, LCD interfacing, and simulation-based verification. While bang-bang control is simple to implement, a PID-based controller would provide substantially finer regulation for applications requiring accurate temperature control.