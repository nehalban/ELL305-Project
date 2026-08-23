> [!info] Experiment
> **Topic:** Arduino-Based Scientific Calculator
> **Input:** 6×4 Matrix Keypad
> **Display:** 16×2 LCD
> **Processing:** Recursive Descent Parser (BODMAS/DMAS)
> **Simulation:** SimulIDE

## 1. Objective

The objective of this experiment is to design and simulate an **Arduino-based calculator** using a matrix keypad and a 16×2 LCD.

The system continuously scans for user input, constructs a mathematical string, and evaluates it using strict operational precedence. The implementation satisfies several advanced requirements:

- **Mathematical Depth:** Handles decimals, parentheses, percentage, and SQRT functions.
- **DMAS Precedence:** Structurally enforces Division, Multiplication, Addition, and Subtraction order.
- **Transaction Logging:** Interfaces with a virtual PC terminal (acting as a printer) to record time-stamped transaction histories.
- **Session Memory:** Implements a navigable history ring-buffer to review past calculations.

## 2. Components and Software

| **Component**        | **Quantity** | **Purpose**                                |
| -------------------- | ------------ | ------------------------------------------ |
| Arduino Uno          | 1            | Main controller and logic processor        |
| 16×2 LCD             | 1            | Equation and result display                |
| 6×4 Matrix Keypad    | 1            | User input (numbers, operators, functions) |
| 10 kΩ Potentiometer  | 1            | LCD contrast adjustment                    |
| 220 Ω Resistor       | 1            | LCD backlight current limiting             |
| PC Terminal / Serial | 1            | Virtual printer for hard-copy logging      |
| SimulIDE             | —            | Circuit simulation                         |

## 3. System Overview

The system consists of five main subsystems:

1. **Input Interface** — A 6×4 matrix keypad captures numerical digits, mathematical operators, and system commands (Clear, All Clear, History).
2. **Processing & Parsing** — The Arduino firmware parses the input string using a Recursive Descent algorithm to evaluate the mathematical result.
3. **Display** — The 16×2 LCD shows the active input buffer and the evaluated result.
4. **Memory Management** — A 5-element circular string array stores the most recent calculations for the History function.
5. **Printer Logging** — A UART Serial connection transmits every evaluated equation and its timestamp to a connected terminal.
## 4. System Logic

To satisfy BODMAS/DMAS rules natively without relying on left-to-right evaluation, the controller uses a **Recursive Descent Parser**.

The input string is evaluated against a hierarchical mathematical grammar. Let the evaluated expression be defined by the following rules:

$$\text{Expression} \rightarrow \text{Term} \pm \text{Term}$$

$$\text{Term} \rightarrow \text{Factor} \times \text{Factor} \mid \text{Factor} \div \text{Factor}$$

$$\text{Factor} \rightarrow \text{Number} \mid (\text{Expression}) \mid \sqrt{\text{Factor}} \mid \text{Factor}^2$$

Because an `Expression` strictly calls a `Term` before evaluating addition or subtraction, multiplication and division are inherently calculated first, satisfying the DMAS requirement.


```mermaid
graph TD
    A[Key Pad Input] --> B{Mode?}
    B -->|Calculator| C[Append to Buffer]
    C --> D{Equals Pressed?}
    D -->|Yes| E[Recursive Descent Parser]
    E --> F[Log to Serial Terminal]
    E --> G[Save to History Buffer]
    F & G --> H[Update LCD]
    B -->|History| I[Navigate Buffer via +/-]
    I --> H
```

## 5. Circuit Diagram

To fulfill the printer interface requirement, the keypad rows and columns were deliberately mapped away from the hardware TX/RX pins (Pins 1 and 0), ensuring the Serial communication line remains unobstructed.

```tikz
\usepackage{circuitikz}

\begin{document}

\begin{circuitikz}[
    european,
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
Calculator System\\
\\
LCD Data: A2--A5\\
LCD Control: A0, A1\\
Keypad Rows: D13--D8\\
Keypad Cols: D7--D4\\
Printer TX/RX: D1, D0};

% ============================================================
% 16x2 LCD
% ============================================================

\node[
    draw,
    thick,
    rounded corners,
    minimum width=3.2cm,
    minimum height=2.3cm,
    align=center
] (lcd) at (6,2.5)
{\textbf{16$\times$2 LCD}\\
RS, EN, D4--D7\\
RW $\rightarrow$ GND};

\draw[->, thick]
    (arduino.east |- 0,2.5)
    -- (3.0,2.5)
    -- (lcd.west);

\node[above] at (2.5,2.5) {\small A0--A5};

\draw
    (lcd.south)
    -- (6,1.0)
    node[ground] {};

% ============================================================
% PASSIVE COMPONENTS FOR LCD
% ============================================================

\draw
    (lcd.east |- 0,3.2)
    -- (8.5,3.2)
    to[R, l=$220\,\Omega$] (10.5,3.2)
    node[right] {\small LED Backlight (A)};

\draw
    (lcd.east |- 0,1.8)
    -- (8.5,1.8)
    to[vR, l=$10\,\mathrm{k}\Omega$] (10.5,1.8)
    node[right] {\small Contrast (V0)};

% ============================================================
% 6x4 KEYPAD
% ============================================================

\node[
    draw,
    thick,
    rounded corners,
    minimum width=2.8cm,
    minimum height=4cm,
    align=center
] (keypad) at (-6,0)
{\textbf{6$\times$4 Keypad}\\Matrix};

\draw[<->, thick]
    (keypad.east |- 0,1.0)
    -- (-3.0,1.0)
    -- (arduino.west |- 0,1.0);

\node[above] at (-4.5,1.0) {\small D13--D8 (Rows)};

\draw[<->, thick]
    (keypad.east |- 0,-1.0)
    -- (-3.0,-1.0)
    -- (arduino.west |- 0,-1.0);

\node[above] at (-4.5,-1.0) {\small D7--D4 (Cols)};

% ============================================================
% SERIAL PRINTER INTERFACE
% ============================================================

\draw[->, thick]
    (arduino.east |- 0,-3.0)
    -- (4.0,-3.0)
    node[right] {\textbf{PC Terminal (Virtual Printer)}};

\node[above] at (2.5,-3.0) {\small TX (D1) / RX (D0)};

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

## 6. Pin Configuration

The Arduino pin assignments used in the updated circuit design are shown below.

|**Arduino Pin**|**Connected Component**|**Function**|
|---|---|---|
|A0|LCD RS|Register Select|
|A1|LCD EN|Enable Signal|
|A2–A5|LCD D4–D7|4-bit Data Bus|
|D13–D8|Keypad Pins (Rows)|Row Scanning|
|D7–D4|Keypad Pins (Cols)|Column Scanning|
|D1 (TX)|PC Terminal|Serial Output (Printer)|

## 7. Firmware

The Arduino firmware manages system states, recursive mathematical parsing, and circular buffer history logging.

```C++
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
byte rowPins[ROWS] = {13, 12, 11, 10, 9, 8}; 
byte colPins[COLS] = {7, 6, 5, 4};           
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
    inHistoryMode = true;
    histViewIndex = histCount - 1;
    displayHistory();
  } else if (key == 'A') {
    inputBuffer = "";
    lcd.clear();
  } else if (key == 'C') {
    if (inputBuffer.length() > 0) inputBuffer.remove(inputBuffer.length() - 1);
    updateDisplay();
  } else if (key == '=') {
    evaluateAndLog();
  } else {
    inputBuffer += key;
    updateDisplay();
  }
}

void handleHistoryMode(char key) {
  if (key == 'H' || key == 'C' || key == 'A') {
    inHistoryMode = false;
    inputBuffer = "";
    lcd.clear();
    return;
  }
  if (histCount == 0) return;
  if (key == '+') { 
    if (histViewIndex < histCount - 1) histViewIndex++;
    displayHistory();
  } else if (key == '-') { 
    if (histViewIndex > 0) histViewIndex--;
    displayHistory();
  } else if (key == '=') {
    inputBuffer = history[histViewIndex]; 
    inHistoryMode = false;
    updateDisplay();
  }
}

void evaluateAndLog() {
  pos = -1; nextChar();
  float result = parseExpression();
  String formattedResult = String(result, 4); 
  String logEntry = inputBuffer + "=" + formattedResult;
  
  Serial.print("["); Serial.print(millis()); Serial.print(" ms] TXN: ");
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

## 8. Control Algorithm

The complete calculation sequence is:

1. Initialize the LCD and UART Serial connection.
    
2. Continuously poll the keypad for button presses.
    
3. If an input character (`0-9`, `.`, `+`, `-`, `*`, `/`, `V`, `S`, `(`, `)`) is pressed, append it to the `inputBuffer` and update the LCD.
    
4. If `=` is pressed:
    
    - Call `parseExpression()` to recursively solve the string according to DMAS.
        
    - Send the full equation, result, and timestamp out via `Serial.println()`.
        
    - Store the transaction string in the circular `history` array.
        
    - Display the result on the LCD.
        
5. If `H` is pressed, enter History Mode:
    
    - Halt normal calculator input.
        
    - Use `+` and `-` keys to navigate the indices of the `history` array, printing stored strings to the LCD.
        
    - Pressing `=` restores the selected historical calculation to the active buffer.
        

## 9. Simulation Results

The system was simulated for complex input variations.

### 9.1 Advanced Precedence & Decimals

For the input string containing mixed precedence and decimals:

$$12.5 + 4 \times 5 =$$

The parser evaluates $4 \times 5$ first, despite it appearing second in the string.

**Expected LCD output:**

Plaintext

```
12.5+4*5
= 32.5000
```

### 9.2 Postfix and Prefix Operations

For the input string utilizing the SQRT function (`V`), Parentheses, and Percentage (`%`):

$$V(100) + 50\% =$$

The algorithm steps deeply into the `Factor` function, applying C++ `<math.h>` calculations.

**Expected LCD output:**

Plaintext

```
V(100)+50%
= 10.5000
```

## 10. Summary of Simulation Results

|**Input String**|**System State**|**Evaluated Output**|**Serial Logging Output**|
|---|---|---|---|
|`12.5+4*5=`|Calculator|`32.5000`|`[1423 ms] TXN: 12.5+4*5=32.5000`|
|`V(100)+50%=`|Calculator|`10.5000`|`[5112 ms] TXN: V(100)+50%=10.5000`|
|`H`|History|`HIST (2/2)`|_(No serial output generated)_|

## 11. Discussion

The simulation demonstrates the successful implementation of an advanced calculator operating entirely on a microcontroller architecture.

### 11.1 Mathematical Functions & Decimals

The `SQRT()` function captures the value immediately following the `V` character and applies the native C++ `sqrt()` function inside the parser. The system natively handles decimals by checking for the `.` character during string parsing. Using a 32-bit IEEE 754 structure, the controller can manipulate very large floating-point numbers up to approximately $3.4 \times 10^{38}$ before encountering overflow limits.

### 11.2 Printer Interface

Because a physical dot-matrix printer was unavailable, the hardware serial pins (TX/RX) were utilized to interface with a PC terminal. The `millis()` function provides a relative time stamp for each transaction, fulfilling the requirement for a maintainable hard-copy file.

## 12. Limitations

### 12.1 History Volatility

To keep a record of what was entered and view past steps, a 5-element circular string array was implemented. However, this memory is highly volatile. Because it relies entirely on the Arduino's limited SRAM, disconnecting power or resetting the microcontroller will permanently destroy the history.

### 12.2 Computational Overhead

The recursive descent parser handles parenthesis processing by suspending the current evaluation and recursively calling itself. While elegant, this requires continuous string manipulation and nested function calls, which are relatively slow and consume stack memory on an 8-bit, 16 MHz microcontroller.

## 13. Possible Improvements

### 13.1 Shunting-Yard & Postfix Notation

The calculator currently uses infix notation, which is standard for human readability but requires a complex parser. A more hardware-efficient improvement would be implementing the Shunting-yard algorithm to convert infix inputs into postfix (Reverse Polish Notation). Postfix notation allows the microcontroller to evaluate expressions linearly using a simple LIFO stack, completely eliminating the need for parentheses processing.

### 13.2 Non-Volatile Memory

The history function could be improved by writing the circular buffer to the Arduino's internal EEPROM (Electrically Erasable Programmable Read-Only Memory), ensuring that past transactions survive system reboots.

## 14. Conclusion

An Arduino-based scientific calculator was successfully designed and simulated using a 6×4 keypad and a 16×2 LCD.

The firmware utilizes a recursive descent parser to accurately evaluate complex mathematical strings containing parentheses, decimals, percentages, and square root functions while strictly adhering to DMAS precedence rules. The integration of a virtual UART printer interface and an active memory buffer allows users to log and review calculation transactions seamlessly.





## Detailed Flow:

```mermaid
graph TD
    Start([System Power On]) --> Setup[Initialize LCD, Keypad, and Serial]
    Setup --> WaitKey[Wait for Key Press]
    WaitKey --> KeyCheck{Key Pressed?}
    KeyCheck -- No --> WaitKey
    
    KeyCheck -- Yes --> ModeCheck{inHistoryMode?}
    
    %% --- CALCULATOR MODE ---
    ModeCheck -- False --> CalcLogic{Which Key?}
    
    CalcLogic -- "'H'" --> EnterHist[Set Mode = True<br>Set Index = Latest]
    EnterHist --> DispHist[Display History Array]
    
    CalcLogic -- "'A'" --> ClearAll[Clear Input Buffer & LCD]
    
    CalcLogic -- "'C'" --> Backspace[Remove Last Char from Buffer]
    Backspace --> UpdLCD[Update LCD with Buffer]
    
    CalcLogic -- "Number / Operator" --> Append[Append Key to Buffer]
    Append --> UpdLCD
    
    CalcLogic -- "'='" --> Eval[evaluateAndLog]
    Eval --> Parse[Recursive Descent Parser<br>Resolves DMAS & Parentheses]
    Parse --> PrintSerial[Serial.print Time & Result]
    PrintSerial --> CheckLimit{History Array Full?}
    
    CheckLimit -- Yes --> ShiftArray[Shift Elements Left<br>Delete Oldest] --> Save[Save to Last Index]
    CheckLimit -- No --> SaveNext[Save to Next Available Index]
    
    Save --> ShowResult[Display Result on LCD]
    SaveNext --> ShowResult
    ShowResult --> KeepResult[Set Buffer = Result for Chaining]
    
    %% --- HISTORY MODE ---
    ModeCheck -- True --> HistLogic{Which Key?}
    
    HistLogic -- "'H', 'C', 'A'" --> ExitHist[Exit History Mode<br>Clear LCD & Buffer]
    
    HistLogic -- "'+'" --> IncIdx[Increment View Index<br>Move Forward in Time]
    IncIdx --> DispHist
    
    HistLogic -- "'-'" --> DecIdx[Decrement View Index<br>Move Backward in Time]
    DecIdx --> DispHist
    
    HistLogic -- "'='" --> Restore[Copy Array String to Buffer<br>Exit History Mode]
    Restore --> UpdLCD
    
    %% --- RETURN LOOPS ---
    UpdLCD --> WaitKey
    ClearAll --> WaitKey
    KeepResult --> WaitKey
    DispHist --> WaitKey
    ExitHist --> WaitKey
```
