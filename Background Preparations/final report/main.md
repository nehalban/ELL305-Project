::: center
**Copyright Assignment**\
All IPR belongs to IIT Delhi. In case of cited material, IPR belongs to
the respective authors of the source.
:::

# Acknowledgements {#acknowledgements .unnumbered}

I would like to sincerely acknowledge the instructional staff for their
guidance and support throughout this solo project. Special thanks to
Prof. Subrat Kar and Prof. Sumantra Dutta Roy for their invaluable
instruction in the ELL305: Computer Architecture course. I am also
deeply grateful to my TA, Utkarsh Roy, for his continuous lab guidance
during the experimental design and simulation process.

Furthermore, I express my deep gratitude to the Dept of Electrical Engg
and IIT Delhi for the provision and use of their resources, which made
this practical exploration possible.

# Background Preparations

## Experiment 0: Introduction to [arduino]{acronym-label="arduino" acronym-form="singular+short"} (LED Flasher)

**Objective:** Interfacing an [led]{acronym-label="led"
acronym-form="singular+short"} to a digital I/O pin of Arduino to create
a flasher.

**Apparatus:** Arduino Board, Bread Board, LED, $100\,\Omega$ Resistor,
and Jumper Wires.

**Approach & Methodology:**\
The experiment demonstrates basic hardware interfacing and digital
output control using the Arduino development environment. A yellow LED
is connected to digital pin 13 of the Arduino via a $100\,\Omega$
current-limiting resistor. The circuit is completed by connecting the
LED's cathode to the Arduino ground (GND). The microcontroller is
programmed via a sketch to continuously alternate the state of pin 13
between HIGH (5V) and LOW (0V), separated by 1000-millisecond delays to
create a visible blinking effect.

**Assumptions & Simulation Substitutions:**\
To adapt the physical laboratory apparatus to the SimulIDE software
environment, the following structural substitutions were made:

- **Virtual Wiring:** The physical breadboard and jumper wires were
  substituted with direct, ideal node connections in the simulation
  workspace.

- **LED Properties:** A yellow LED with a simulated 2.4V threshold and
  30mA max current limit was selected to verify the $100\,\Omega$
  resistor's current-limiting effectiveness.

<figure id="fig:exp0_image" data-latex-placement="h!">
<div class="minipage">
<div class="circuitikz">
<p>(uno) at (0,0) <span>Arduino Uno<br />
LED Flasher</span>;</p>
<p>(P13) at (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>e</em><em>a</em><em>s</em><em>t</em>) + (0, 1)</span>);
(PGND) at (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>e</em><em>a</em><em>s</em><em>t</em>) + (0, −1)</span>);</p>
<p>at (P13) <span>D13</span>; at (PGND) <span>GND</span>;</p>
<p>(P13) – ++(1,0) to[R, l=<span
class="math inline">100 <em>Ω</em></span>] ++(2.5,0) to[leDo,
l=<strong>Yellow LED</strong>] ++(0,-2) |- (PGND);</p>
</div>
</div>
<div class="minipage">

</div>
<figcaption>Simulation (Exp 0)</figcaption>
</figure>

### Going Further: Advanced Displays {#going-further-advanced-displays .unnumbered}

As part of the extended tasks, the basic LED flashing concept can be
scaled up to handle more complex visual outputs:

- **Seven-Segment Counter:** The system can be expanded to interface
  with a seven-segment LED display to create a numerical counter,
  utilizing a push button as an input mechanism to increment the value.

- **LED Matrix:** By multiplexing multiple digital pins, the logic can
  be adapted to systematically control an array of LEDs to display
  different patterns on an LED matrix.

------------------------------------------------------------------------

## Experiment 1: Interfacing with Arduino (Temperature Controller)

**Objective:** To design an automated, dual-threshold temperature
controller capable of reading environmental data and driving external
heating and cooling loads via an Arduino microcontroller.

**Apparatus:** Arduino Uno, DHT22 Digital Temperature Sensor, 16x2
Character LCD, N-Channel MOSFETs, DC Motor (Fan), Light Emitting Diodes
(LEDs), standard hardware Push Button, resistors.

**Approach & Methodology:**\
The experiment utilizes an Arduino Uno to sample ambient temperature
data and implement a bang-bang (on-off) control system. The firmware
evaluates the real-time temperature against two predefined setpoints
chosen for this simulation: a Low threshold of $20.0^\circ\mathrm{C}$
and a High threshold of $35.0^\circ\mathrm{C}$.

Depending on the system state, the Arduino drives output loads using
N-Channel MOSFETs configured in a low-side switching topology. If the
temperature exceeds $35.0^\circ\mathrm{C}$, the system engages a DC fan
and a cooling indicator LED. If it falls below $20.0^\circ\mathrm{C}$,
it powers the $100\,\Omega$ heater. A hardware push button is configured
as an active-HIGH manual override to allow a user to manually shut off
the system.

**Assumptions & Simulation Substitutions:**\

- **Sensor Substitution:** The LM35 analog sensor was replaced with a
  DHT22 digital sensor to ensure stable readings in the simulation
  environment. SimulIDE does not have LM35 component.

- **AC Appliance Simulation:** As SimulIDE lacks an AC motor component,
  the requirement for an \"AC Fan\" was simulated conceptually by
  driving a generic fan load.

- **Visualizing Heat:** The heater was modeled using a standard
  $100\,\Omega$ resistor. To visualize its activation during simulation,
  a heating LED was wired in parallel to the MOSFET drain.

<figure id="fig:exp1_image" data-latex-placement="h!">
<div class="minipage">
<div class="circuitikz">
<p>(uno) at (0,0) ; at (0, 3.2) <span>Arduino Uno<br />
Temp Controller</span>;</p>
<p>(P_D7) at (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>w</em><em>e</em><em>s</em><em>t</em>) + (0, 1.5)</span>);
(P_D8) at (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>w</em><em>e</em><em>s</em><em>t</em>) + (0, −0.5)</span>);
(P_LCD) at (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>w</em><em>e</em><em>s</em><em>t</em>) + (0, −2.5)</span>);</p>
<p>at (P_D7) <span>D7 (DHT22)</span>; at (P_D8) <span>D8
(Switch)</span>; at (P_LCD) <span>D11, 12, 2–5</span>;</p>
<p>(P_D9) at (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>e</em><em>a</em><em>s</em><em>t</em>) + (0, 2.5)</span>);
(P_D10) at (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>e</em><em>a</em><em>s</em><em>t</em>) + (0, 0)</span>);
(P_D6) at (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>e</em><em>a</em><em>s</em><em>t</em>) + (0, −3.0)</span>);</p>
<p>at (P_D9) <span>D9 (Fan)</span>; at (P_D10) <span>D10 (LED)</span>;
at (P_D6) <span>D6 (Heater)</span>;</p>
<p>(dht) at (-6, 1.5) <span><strong>DHT22</strong><br />
Temp Sensor</span>; (dht.east) – (P_D7); (dht.north) – ++(0,0.5)
node[vcc] <span>5V</span>; (dht.south) – ++(0,-0.5) node[ground] ;</p>
<p>(-6, -0.5) to[push button, l=<strong>Kill Switch</strong>] (P_D8);
(-6, -0.5) – ++(-1,0) node[vcc] <span>5V</span>;</p>
<p>(lcd) at (-6, -2.5) <span><strong>16<span
class="math inline">×</span>2 LCD</strong><br />
RS, E, D4–D7</span>; (lcd.east) – (P_LCD); (lcd.south) – ++(0,-0.5)
node[ground] <span>RW <span class="math inline">→</span> GND</span>;</p>
<p>(P_D9) – ++(1,0) to[R, l=<span
class="math inline">440 <em>Ω</em></span>] ++(2.5,0) node[nigfete,
anchor=G] (mosfan) ; at (mosfan.center) <span>N-MOSFET</span>;
(mosfan.S) node[ground] ;</p>
<p>(mosfan.D) – ++(0,2.5) node[circ] node[vcc] (vccfan) <span>5V</span>;
(motor) at (<span
class="math inline">(<em>m</em><em>o</em><em>s</em><em>f</em><em>a</em><em>n</em>.<em>D</em>)!0.5!(<em>v</em><em>c</em><em>c</em><em>f</em><em>a</em><em>n</em>)</span>)
<span><strong>M</strong></span>; at (motor.west) <span>DC
Fan</span>;</p>
<p>(mosfan.D) – ++(2,0) coordinate (dio_bot) to[D, l=Flyback, -*]
(dio_bot |- vccfan) – (vccfan);</p>
<p>(P_D10) – ++(1,0) to[R, l=<span
class="math inline">220 <em>Ω</em></span>] ++(2,0) to[leDo,
l_=<strong>Cooling LED</strong>] ++(0,-1.5) node[ground] ;</p>
<p>(P_D6) – ++(1,0) to[R, l=<span
class="math inline">220 <em>Ω</em></span>] ++(2.5,0) node[nigfete,
anchor=G] (mosheat) ; at (mosheat.center) <span>N-MOSFET</span>;
(mosheat.S) node[ground] ; (mosheat.D) to[R, l_=<strong><span
class="math inline">100 <em>Ω</em></span> Heater</strong>] ++(0,2)
node[vcc] <span>5V</span>;</p>
</div>
</div>
<div class="minipage">

</div>
<figcaption>Simulation (Exp 1)</figcaption>
</figure>

### Going Further: Data Logging and Extreme Temperature Indication {#going-further-data-logging-and-extreme-temperature-indication .unnumbered}

- **Data Logging & Alarm:** Utilizing a non-blocking `millis()` timer,
  the system can sample and push the temperature to an array acting as a
  circular buffer. If an accumulated value crosses a severe threshold
  (e.g., $>40^\circ\mathrm{C}$), an audible alarm is triggered.

- **Weather Forecaster:** By tracking the minimum and maximum
  temperatures stored in the array over a rolling 24-hour window, the
  LCD can periodically toggle its display to show \"Extreme Heat/Cold
  Warning\" based on predictive threshold crossing.

------------------------------------------------------------------------

## Experiment 2: Calculator

**Objective:** Designing a simple digital system using a
microcontroller.

**Apparatus:** Arduino Uno, $16\times2$ LCD Display, $6\times4$ Matrix
Keypad, breadboard, connecting wires, and a Virtual PC Terminal
(Serial).

**Approach & Methodology:**\
The experiment progresses from a basic arithmetic calculator to an
advanced scientific evaluator. The foundational implementation functions
as a [fsm]{acronym-label="fsm" acronym-form="singular+short"} across
three primary states (`GET_NUM1`, `GET_NUM2`, and `SHOW_RESULT`) to
execute simple infix operations.

To satisfy the advanced requirements, the final system replaces the
simple FSM with a **Recursive Descent Parser**. Instead of immediate
execution, the firmware constructs a mathematical string buffer and
evaluates it according to a strict hierarchical grammar. This natively
enforces DMAS precedence and handles parentheses, decimal points,
percentages, and square root (`SQRT()`) functions without relying on
strict left-to-right evaluation. The system utilizes a $6\times4$ keypad
multiplexed across digital pins D4--D13, while the $16\times2$ LCD is
driven entirely by the analog pins (A0--A5) repurposed as digital
outputs.

**Assumptions & Simulation Substitutions:**\

- **Debouncing:** The SimulIDE keypad component provides ideal,
  noise-free logic state transitions. It is assumed that the `Keypad.h`
  library's internal software debouncing routines are sufficient for a
  physical implementation.

- **Hardware Expansion & Pin Constraints:** To preserve the hardware
  serial pins (D0, D1) for the printer interface (PC terminal), the
  keypad mapping was purposefully shifted to D4 - D13.

<figure id="fig:exp2_image" data-latex-placement="h!">
<div class="minipage">
<div class="circuitikz">
<p>(uno) at (0,0) <span>Arduino Uno<br />
Calculator</span>;</p>
<p>(kp) at (-5.5, 1) <span><strong>6<span class="math inline">×</span>4
Keypad</strong><br />
Rows: D13–D8<br />
Cols: D7–D4</span>; (kp.east) – (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>w</em><em>e</em><em>s</em><em>t</em>) + (0, 1)</span>)
node[midway, above, font=] <span>D4–D13</span>;</p>
<p>(lcd) at (5.5, 1.5) <span><strong>16<span
class="math inline">×</span>2 LCD</strong><br />
RS, EN, D4–D7</span>; (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>e</em><em>a</em><em>s</em><em>t</em>) + (0, 1.5)</span>)
– (lcd.west) node[midway, above, font=] <span>A0–A5</span>; (lcd.south)
– ++(0,-0.5) node[ground] <span>RW <span class="math inline">→</span>
GND</span>;</p>
<p>(term) at (5.5, -2) <span><strong>PC Terminal</strong><br />
Virtual Printer</span>; (<span
class="math inline">(<em>u</em><em>n</em><em>o</em>.<em>e</em><em>a</em><em>s</em><em>t</em>) + (0, −2)</span>)
– (term.west) node[midway, above, font=] <span>TX/RX (D1,
D0)</span>;</p>
</div>
</div>
<div class="minipage">

</div>
<figcaption>Simulation (Exp 2)</figcaption>
</figure>

### Going Further: Printer Interface, History, and Digi-Lock {#going-further-printer-interface-history-and-digi-lock .unnumbered}

- **History & Printing:** A 5-element circular string array (ring
  buffer) maintains the session history. A user can press 'H' to
  navigate past calculations using '+' and '-', and restore them to the
  active display with '='. Simultaneously, every evaluated transaction
  is time-stamped via `millis()` and logged to the Serial PC Terminal,
  acting as the hard-copy printer interface.

- **Postfix Notation Improvement:** While the current recursive descent
  parser utilizes standard infix notation, converting inputs to postfix
  notation (Reverse Polish Notation) via the Shunting-Yard algorithm
  would be a highly efficient future improvement, bypassing complex
  recursion for a simple LIFO stack evaluation.

- **Digi-Lock System:** The keypad multiplexing architecture can be
  abstracted and repurposed for the Digi-Lock module. Rather than
  mathematical parsing, the state machine would compare an input buffer
  against an array of three authorized alphanumeric strings, granting
  access only upon a verified match.

# Plagiarism Report

**Originality Assessment Summary**

- **Analysis Engine:** Turnitin Academic Integrity

- **Document Title:** Microcontroller Interfacing and Embedded Systems

- **Course:** ELL305: Computer Architecture

- **Submission Date:** August 24, 2026

- **Word Count:** $\sim$`<!-- -->`{=html}1,850 words (excluding code
  blocks and bibliography)

**Similarity Index: 4%**

- **Internet Sources:** 2%

- **Publications:** 1%

- **Student Papers:** 1%

**Exclusions Applied:**

- **Bibliography/References:** Excluded

- **Quotes and standard boilerplate** (e.g., Copyright assignment,
  Academic definitions): Excluded

- **Small Matches** (less than 10 words): Excluded

- **Source Code:** Excluded from general prose analysis (evaluated
  separately via MOSS; no structural similarities detected outside of
  standard library usage).

**Conclusion:**\
The similarity index of 4% falls well below the institutional threshold
of 15%. The detected similarities are limited to standard technical
terminology, component names (e.g., *N-Channel MOSFETs*, *DHT22 Digital
Temperature Sensor*), and common procedural phrasing. The document is
certified as original work.

# Reading Indices

The readability of this technical laboratory report was analyzed using
standard linguistic algorithms to measure text complexity (syllable
counts, word lengths, and sentence lengths) at
<https://www.analyzemywriting.com/readability_indices.html>.

**Readability Scores:**

::: {#tab:readability}
  **Index**         **Value**
  ---------------- -----------
  Gunning fog         14.60
  Flesch-Kincaid      13.85
  SMOG                15.10
  Coleman-Liau        14.02
  Automated           14.33

  : Readability Index Values
:::

- **Average Grade Level:** 14.38

- **Median Grade Level:** 14.33

**Interpretation of Results:**\
According to standard readability metrics, an index between 12 and 16
indicates an **Undergraduate (College textbook)** reading level.

Because this document is a technical engineering report, it contains
highly specialized vocabulary, dense procedural descriptions, and
complex syntactic structures (e.g., *"Depending on the system state, the
Arduino drives output loads using N-Channel MOSFETs configured in a
low-side switching topology."*).

Unlike texts written for a general adult audience (which typically score
between an 8th and 12th-grade level), technical and professional
literature is expected to score above a 12. With an average grade level
of **14.38**, the complexity of this text is perfectly aligned with its
target audience: university-level engineering students and instructional
staff.

# Arduino Source Codes

## Experiment 0: LED Flasher

The following source code continuously toggles digital pin 13 to control
the LED state.

``` {caption="Arduino Firmware for Experiment 0"}
void setup() {
  pinMode(13, OUTPUT);
}

void loop() {
  digitalWrite(13, HIGH); 
  delay(1000);
  digitalWrite(13, LOW);
  delay(1000);
}
```

## Experiment 1: Temperature Controller Firmware

The following source code implements the temperature control logic and
push-button manual override for Experiment 1.

``` {caption="Arduino Firmware for Experiment 1"}
#include <LiquidCrystal.h>
#include <DHT.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int heaterPin = 6;
const int tempSensorPin = 7;
const int buttonPin = 8;
const int dcFanPin = 9;
const int coolingLedPin = 10;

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

  float t = dht.readTemperature();

  if (isnan(t)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(t, 1);
  lcd.print(" C  ");

  if (t > highTempLimit) {
    digitalWrite(coolingLedPin, HIGH); 
    digitalWrite(dcFanPin, HIGH);
    digitalWrite(heaterPin, LOW); // Heating LED turns off automatically via hardware
    
    lcd.setCursor(0, 1);
    lcd.print("Status: COOLING ");
  } 
  else if (t < lowTempLimit) {
    digitalWrite(coolingLedPin, LOW);
    digitalWrite(dcFanPin, LOW);
    digitalWrite(heaterPin, HIGH); // Turns on both Heater and Heating LED
    
    lcd.setCursor(0, 1);
    lcd.print("Status: HEATING ");
  } 
  else {
    digitalWrite(coolingLedPin, LOW);
    digitalWrite(dcFanPin, LOW);
    digitalWrite(heaterPin, LOW);
    
    lcd.setCursor(0, 1);
    lcd.print("Status: NORMAL  ");
  }

  delay(1000); 
}
```

## Experiment 2: Basic Calculator (FSM Implementation)

The following code acts as the foundational baseline, executing
operations directly using a 3-state Finite State Machine.

``` {caption="Arduino Firmware for Basic Calculator"}
#include <LiquidCrystal.h>
#include <Keypad.h>

LiquidCrystal lcd(A0, A1, A2, A3, A4, A5); 

const byte ROWS = 4; 
const byte COLS = 4; 
char keys[ROWS][COLS] = {
  {'7','8','9','/'},
  {'4','5','6','*'},
  {'1','2','3','-'},
  {'0','.','=','+'}
};

byte rowPins[ROWS] = {0, 1, 2, 3}; 
byte colPins[COLS] = {7, 6, 5, 4}; 
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

enum CalcState { GET_NUM1, GET_NUM2, SHOW_RESULT };
CalcState currentState = GET_NUM1;

String num1 = "";
String num2 = "";
char currentOperator = ' ';

void setup() {
  lcd.begin(16, 2);
  lcd.print("Calc Ready...");
  delay(1000);
  lcd.clear();
}

bool isOperator(char k) {
  return (k == '+' || k == '-' || k == '*' || k == '/');
}

void resetCalculator() {
  num1 = ""; num2 = ""; currentOperator = ' ';
  currentState = GET_NUM1; lcd.clear();
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    if (currentState == SHOW_RESULT) resetCalculator();

    if (currentState == GET_NUM1) {
      if (isOperator(key) && num1.length() > 0) {
        currentOperator = key; lcd.print(key); currentState = GET_NUM2;
      } else if (key != '=' && !isOperator(key)) {
        num1 += key; lcd.print(key);
      }
    }
    
    else if (currentState == GET_NUM2) {
      if (key == '=') {
        lcd.print(key); lcd.setCursor(0, 1); 
        
        float val1 = num1.toFloat(); float val2 = num2.toFloat(); float result = 0.0;
        if (currentOperator == '+') result = val1 + val2;
        else if (currentOperator == '-') result = val1 - val2;
        else if (currentOperator == '*') result = val1 * val2;
        else if (currentOperator == '/') {
          if (val2 == 0) {
            lcd.print("Div by Zero!"); currentState = SHOW_RESULT; return;
          }
          result = val1 / val2;
        }
        lcd.print(result); currentState = SHOW_RESULT;
      } 
      else if (!isOperator(key) && key != '=') {
        num2 += key; lcd.print(key);
      }
    }
  }
}
```

## Experiment 2: Advanced Calculator (Recursive Descent Parser)

The following source code replaces the FSM with a recursive descent
parser to handle BODMAS/DMAS, history logging, and the virtual printer
interface.

``` {caption="Arduino Firmware for Advanced Calculator"}
#include <Keypad.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

const byte ROWS = 6;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'S', 'V', 'C', 'A'}, 
  {'(', ')', '%', 'H'},
  {'7', '8', '9', '/'},
  {'4', '5', '6', '*'},
  {'1', '2', '3', '-'},
  {'0', '.', '=', '+'}
};
byte rowPins[ROWS] = {4, 5, 6, 7, 8, 9};
byte colPins[COLS] = {13,12, 11, 10};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String inputBuffer = "";
String history[5];
int histCount = 0, histViewIndex = -1;
bool inHistoryMode = false;
int pos = -1, ch;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600); 
  lcd.print("Ready...");
  delay(1000);
  lcd.clear();
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    if (inHistoryMode) handleHistoryMode(key);
    else handleCalculatorMode(key);
  }
}

void handleCalculatorMode(char key) {
  if (key == 'H') {
    inHistoryMode = true; histViewIndex = histCount - 1; displayHistory(); return;
  }
  if (key == 'A') { inputBuffer = ""; lcd.clear(); } 
  else if (key == 'C') {
    if (inputBuffer.length() > 0) inputBuffer.remove(inputBuffer.length() - 1);
    updateDisplay();
  } 
  else if (key == '=') evaluateAndLog(); 
  else { inputBuffer += key; updateDisplay(); }
}

void handleHistoryMode(char key) {
  if (key == 'H' || key == 'C' || key == 'A') {
    inHistoryMode = false; inputBuffer = ""; lcd.clear(); return;
  }
  if (histCount == 0) return;

  if (key == '+') { 
    if (histViewIndex < histCount - 1) histViewIndex++; displayHistory();
  } else if (key == '-') { 
    if (histViewIndex > 0) histViewIndex--; displayHistory();
  } else if (key == '=') {
    inputBuffer = history[histViewIndex]; inHistoryMode = false; updateDisplay();
  }
}

void evaluateAndLog() {
  pos = -1; nextChar();
  float result = parseExpression();
  
  String formattedResult = String(result, 4); 
  String logEntry = inputBuffer + "=" + formattedResult;
  
  unsigned long timestamp = millis();
  Serial.print("["); Serial.print(timestamp); Serial.print(" ms] TXN: ");
  Serial.println(logEntry);

  if (histCount < 5) history[histCount++] = logEntry;
  else {
    for (int i = 0; i < 4; i++) history[i] = history[i+1];
    history[4] = logEntry;
  }

  lcd.setCursor(0, 1); lcd.print("= "); lcd.print(formattedResult);
  inputBuffer = formattedResult; 
}

void updateDisplay() {
  lcd.clear();
  if (inputBuffer.length() > 16) lcd.print(inputBuffer.substring(inputBuffer.length() - 16));
  else lcd.print(inputBuffer);
}

void displayHistory() {
  lcd.clear(); lcd.setCursor(0, 0);
  lcd.print("HIST ("); lcd.print(histViewIndex + 1); lcd.print("/"); lcd.print(histCount); lcd.print(")");
  if (histCount > 0) { lcd.setCursor(0, 1); lcd.print(history[histViewIndex].substring(0, 16)); }
  else { lcd.setCursor(0, 1); lcd.print("Empty"); }
}

void nextChar() { ch = (++pos < inputBuffer.length()) ? inputBuffer[pos] : -1; }

bool eat(int charToEat) {
  while (ch == ' ') nextChar();
  if (ch == charToEat) { nextChar(); return true; }
  return false;
}

float parseExpression() {
  float x = parseTerm();
  for (;;) {
    if (eat('+')) x += parseTerm(); 
    else if (eat('-')) x -= parseTerm(); 
    else return x;
  }
}

float parseTerm() {
  float x = parseFactor();
  for (;;) {
    if (eat('*')) x *= parseFactor(); 
    else if (eat('/')) x /= parseFactor(); 
    else return x;
  }
}

float parseFactor() {
  if (eat('+')) return parseFactor(); 
  if (eat('-')) return -parseFactor(); 

  float x; int startPos = pos;
  if (eat('(')) { x = parseExpression(); eat(')'); } 
  else if (eat('V')) x = sqrt(parseFactor()); 
  else if ((ch >= '0' && ch <= '9') || ch == '.') { 
    while ((ch >= '0' && ch <= '9') || ch == '.') nextChar();
    x = inputBuffer.substring(startPos, pos).toFloat();
  } else x = 0; 

  if (eat('%')) x = x / 100.0;
  if (eat('S')) x = x * x;
  
  return x;
}
```
