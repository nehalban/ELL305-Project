
```latex
\documentclass[11pt, a4paper]{article}

% --- Packages ---
\usepackage[margin=1in]{geometry}
\usepackage[european]{circuitikz}
\usepackage{tikz}
\usepackage{graphicx}             % For including the Mermaid flowchart PNG
\usepackage{listings}             % For code formatting in Appendix
\usepackage{xcolor}               % For code syntax highlighting
\usepackage{hyperref}

% --- Code Syntax Highlighting Setup ---
\lstset{
    language=C++,
    basicstyle=\ttfamily\footnotesize,
    keywordstyle=\color{blue},
    stringstyle=\color{red},
    commentstyle=\color{green!60!black},
    numbers=left,
    numberstyle=\tiny\color{gray},
    stepnumber=1,
    breaklines=true,
    frame=single,
    captionpos=b
}

\begin{document}

% --- MAIN REPORT CONTENT ---
\section{Background Preparations}

% ==========================================
% EXPERIMENT 0
% ==========================================
\subsection{Experiment 0: Introduction to Arduino (LED Flasher)}

\textbf{Objective:} Interfacing an LED to a digital I/O pin of Arduino to create a flasher.

\vspace{0.4cm}
\noindent\textbf{Apparatus:} Arduino Board, Bread Board, LED, $100\,\Omega$ Resistor, and Jumper Wires.

\vspace{0.3cm}
\noindent\textbf{Approach \& Methodology:}\\
The experiment demonstrates basic hardware interfacing and digital output control using the Arduino development environment. A yellow LED is connected to digital pin 13 of the Arduino via a $100\,\Omega$ current-limiting resistor. The circuit is completed by connecting the LED's cathode to the Arduino ground (GND). The microcontroller is programmed via a sketch to continuously alternate the state of pin 13 between HIGH (5V) and LOW (0V), separated by 1000-millisecond delays to create a visible blinking effect.

\vspace{0.3cm}
\noindent\textbf{Assumptions \& Simulation Substitutions:}\\
To adapt the physical laboratory apparatus to the SimulIDE software environment, the following structural substitutions were made:
\begin{itemize}
    \item \textbf{Virtual Wiring:} The physical breadboard and jumper wires were substituted with direct, ideal node connections in the simulation workspace.
    \item \textbf{LED Properties:} A yellow LED with a simulated 2.4V threshold and 30mA max current limit was selected to verify the $100\,\Omega$ resistor's current-limiting effectiveness.
\end{itemize}

% --- EXPERIMENT 0 SCHEMATIC ---
\begin{figure}[h!]
    \centering
    
    % --- LEFT COLUMN: CircuiTikZ Schematic ---
    \begin{minipage}{0.48\textwidth}
        \centering
        \begin{circuitikz}[line width=0.8pt, font=\sffamily, scale=0.75, transform shape]
            % Arduino Box
            \node[draw, thick, rounded corners, minimum width=3.5cm, minimum height=4.5cm, align=center] (uno) at (0,0) {Arduino Uno\\[2mm]\normalsize LED Flasher};
            
            % Pins
            \coordinate (P13) at ($(uno.east) + (0, 1)$);
            \coordinate (PGND) at ($(uno.east) + (0, -1)$);
            
            \node[left=2pt, font=\small] at (P13) {D13};
            \node[left=2pt, font=\small] at (PGND) {GND};
            
            % Circuit
            \draw (P13) -- ++(1,0) to[R, l=$100\,\Omega$] ++(2.5,0) to[leDo, l=\textbf{Yellow LED}] ++(0,-2) |- (PGND);
        \end{circuitikz}
        \caption{SimulIDE Circuit Schematic}
        \label{fig:exp0_circuit}
    \end{minipage}\hfill % \hfill pushes the two minipages to the edges
    % --- RIGHT COLUMN: Included Image ---
    \begin{minipage}{0.48\textwidth}
        \centering
        \includegraphics[width=\linewidth]{simul_exp0.png} 
        \caption{Simulation}
        \label{fig:exp0_image}
    \end{minipage}
    
\end{figure}
\vspace{-1.2cm}
\subsubsection*{Going Further: Advanced Displays}
As part of the extended tasks, the basic LED flashing concept can be scaled up to handle more complex visual outputs:
\begin{itemize}
    \item \textbf{Seven-Segment Counter:} The system can be expanded to interface with a seven-segment LED display to create a numerical counter, utilizing a push button as an input mechanism to increment the value.
    \item \textbf{LED Matrix:} By multiplexing multiple digital pins, the logic can be adapted to systematically control an array of LEDs to display different patterns on an LED matrix.
\end{itemize}

\vspace{0.2cm}
\hrule
\vspace{0.2cm}

% ==========================================
% EXPERIMENT 1
% ==========================================
\subsection{Experiment 1: Interfacing with Arduino (Temperature Controller)}

\textbf{Objective:} To design an automated, dual-threshold temperature controller capable of reading environmental data and driving external heating and cooling loads via an Arduino microcontroller.

\vspace{0.3cm}
\noindent\textbf{Apparatus:} Arduino Uno, DHT22 Digital Temperature Sensor, 16x2 Character LCD, N-Channel MOSFETs, DC Motor (Fan), Light Emitting Diodes (LEDs), standard hardware Push Button, resistors.

\vspace{0.3cm}
\noindent\textbf{Approach \& Methodology:}\\
The experiment utilizes an Arduino Uno to sample ambient temperature data and implement a bang-bang (on-off) control system. The firmware evaluates the real-time temperature against two predefined setpoints chosen for this simulation: a Low threshold of $20.0^\circ\mathrm{C}$ and a High threshold of $35.0^\circ\mathrm{C}$. 

Depending on the system state, the Arduino drives output loads using N-Channel MOSFETs configured in a low-side switching topology. If the temperature exceeds $35.0^\circ\mathrm{C}$, the system engages a DC fan and a cooling indicator LED. If it falls below $20.0^\circ\mathrm{C}$, it powers the $100\,\Omega$ heater. A hardware push button is configured as an active-HIGH manual override to allow a user to manually shut off the system.

\vspace{0.3cm}
\noindent\textbf{Assumptions \& Simulation Substitutions:}\\
\vspace{-0.5cm}
\begin{itemize}
    \item \textbf{Sensor Substitution:} The LM35 analog sensor was replaced with a DHT22 digital sensor to ensure stable readings in the simulation environment. SimulIDE does not have LM35 component.
    \item \textbf{AC Appliance Simulation:} As SimulIDE lacks an AC motor component, the requirement for an "AC Fan" was simulated conceptually by driving a generic fan load.
    \item \textbf{Visualizing Heat:} The heater was modeled using a standard $100\,\Omega$ resistor. To visualize its activation during simulation, a heating LED was wired in parallel to the MOSFET drain.
\end{itemize}
\vspace{-0.2cm}

% --- EXPERIMENT 1 SCHEMATIC ---


\begin{figure}[h!]
    % Global \centering removed to allow pushing to the margins
    
    % --- LEFT COLUMN: CircuiTikZ Schematic (Aligned Left) ---
    \begin{minipage}[t]{0.48\textwidth}
        \raggedright % Flushes the circuit diagram completely to the left margin
        \begin{circuitikz}[line width=0.8pt, font=\sffamily, scale=0.5, transform shape]
            % Central Microcontroller (Arduino Uno)
            \node[draw, thick, rounded corners, minimum width=4.5cm, minimum height=8.5cm, align=center] (uno) at (0,0) {};
            \node[font=\Large\bfseries, align=center] at (0, 3.2) {Arduino Uno\\\vspace{0.2cm}\normalsize Temp Controller};
        
            % Left Pins (Inputs)
            \coordinate (P_D7) at ($(uno.west) + (0, 1.5)$);
            \coordinate (P_D8) at ($(uno.west) + (0, -0.5)$);
            \coordinate (P_LCD) at ($(uno.west) + (0, -2.5)$);
            
            \node[right=2pt, font=\small] at (P_D7) {D7 (DHT22)};
            \node[right=2pt, font=\small] at (P_D8) {D8 (Switch)};
            \node[right=2pt, font=\small] at (P_LCD) {D11, 12, 2--5};
        
            % Right Pins (Outputs)
            \coordinate (P_D9)  at ($(uno.east) + (0, 2.5)$);
            \coordinate (P_D10) at ($(uno.east) + (0, 0)$);
            \coordinate (P_D6)  at ($(uno.east) + (0, -3.0)$);
        
            \node[left=2pt, font=\small] at (P_D9) {D9 (Fan)};
            \node[left=2pt, font=\small] at (P_D10) {D10 (LED)};
            \node[left=2pt, font=\small] at (P_D6) {D6 (Heater)};
        
            % Input Devices (Left Side)
            \node[draw, thick, minimum width=2.5cm, minimum height=1.2cm, align=center] (dht) at (-6, 1.5) {\textbf{DHT22}\\Temp Sensor};
            \draw (dht.east) -- (P_D7);
            \draw (dht.north) -- ++(0,0.5) node[vcc] {5V};
            \draw (dht.south) -- ++(0,-0.5) node[ground] {};
        
            \draw (-6, -0.5) to[push button, l=\textbf{Kill Switch}] (P_D8);
            \draw (-6, -0.5) -- ++(-1,0) node[vcc] {5V};
        
            \node[draw, thick, minimum width=3cm, minimum height=1.5cm, align=center] (lcd) at (-6, -2.5) {\textbf{16$\times$2 LCD}\\RS, E, D4--D7};
            \draw[<-] (lcd.east) -- (P_LCD);
            \draw (lcd.south) -- ++(0,-0.5) node[ground] {RW $\to$ GND};
        
            % Output Devices (Right Side)
            \draw (P_D9) -- ++(1,0) to[R, l=$440\,\Omega$] ++(2.5,0) node[nigfete, anchor=G] (mosfan) {};
            \node[right=10pt, font=\small\bfseries] at (mosfan.center) {N-MOSFET};
            \draw (mosfan.S) node[ground] {};
            
            \draw (mosfan.D) -- ++(0,2.5) node[circ] {} node[vcc] (vccfan) {5V};
            \node[draw, circle, thick, fill=white, minimum size=0.6cm] (motor) at ($(mosfan.D)!0.5!(vccfan)$) {\textbf{M}};
            \node[left=5pt, font=\small] at (motor.west) {DC Fan};
            
            \draw (mosfan.D) -- ++(2,0) coordinate (dio_bot) to[D, l=Flyback, -*] (dio_bot |- vccfan) -- (vccfan);
        
            \draw (P_D10) -- ++(1,0) to[R, l=$220\,\Omega$] ++(2,0) to[leDo, l_=\textbf{Cooling LED}] ++(0,-1.5) node[ground] {};
        
            \draw (P_D6) -- ++(1,0) to[R, l=$220\,\Omega$] ++(2.5,0) node[nigfete, anchor=G] (mosheat) {};
            \node[right=10pt, font=\small\bfseries] at (mosheat.center) {N-MOSFET};
            \draw (mosheat.S) node[ground] {};
            \draw (mosheat.D) to[R, l_=\textbf{$100\,\Omega$ Heater}] ++(0,2) node[vcc] {5V};
        \end{circuitikz}
        \caption{SimulIDE Circuit Schematic}
        \label{fig:exp1_circuit}
    \end{minipage}%
    \hfill % Maximizes the empty space between the two minipages
    % --- RIGHT COLUMN: Included Image (Aligned Right) ---
    \begin{minipage}[t]{0.48\textwidth}
        \raggedleft % Flushes the image completely to the right margin
        % Scaled to 0.95 to ensure it doesn't accidentally exceed the minipage boundary
        \includegraphics[width=0.95\linewidth]{simul_exp1.png} 
        \caption{Simulation}
        \label{fig:exp1_image}
    \end{minipage}
    
\end{figure}


\subsubsection*{Going Further: Data Logging and Extreme Temperature Indication}
\begin{itemize}
    \item \textbf{Data Logging \& Alarm:} Utilizing a non-blocking \texttt{millis()} timer, the system can sample and push the temperature to an array acting as a circular buffer. If an accumulated value crosses a severe threshold (e.g., $>40^\circ\mathrm{C}$), an audible alarm is triggered.
    \item \textbf{Weather Forecaster:} By tracking the minimum and maximum temperatures stored in the array over a rolling 24-hour window, the LCD can periodically toggle its display to show "Extreme Heat/Cold Warning" based on predictive threshold crossing.
\end{itemize}

\vspace{0.3cm}
\hrule
\vspace{0.3cm}
% ==========================================
% EXPERIMENT 2
% ==========================================
\subsection{Experiment 2: Calculator}

\textbf{Objective:} Designing a simple digital system using a microcontroller.

\vspace{0.3cm}
\noindent\textbf{Apparatus:} Arduino Uno, $16\times2$ LCD Display, $6\times4$ Matrix Keypad, breadboard, connecting wires, and a Virtual PC Terminal (Serial).

\vspace{0.3cm}
\noindent\textbf{Approach \& Methodology:}\\
The experiment progresses from a basic arithmetic calculator to an advanced scientific evaluator. The foundational implementation functions as a finite state machine (FSM) across three primary states (\texttt{GET\_NUM1}, \texttt{GET\_NUM2}, and \texttt{SHOW\_RESULT}) to execute simple infix operations. 

To satisfy the advanced requirements, the final system replaces the simple FSM with a \textbf{Recursive Descent Parser}. Instead of immediate execution, the firmware constructs a mathematical string buffer and evaluates it according to a strict hierarchical grammar. This natively enforces DMAS precedence and handles parentheses, decimal points, percentages, and square root (\texttt{SQRT()}) functions without relying on strict left-to-right evaluation. The system utilizes a $6\times4$ keypad multiplexed across digital pins D4--D13, while the $16\times2$ LCD is driven entirely by the analog pins (A0--A5) repurposed as digital outputs.

\vspace{0.3cm}
\noindent\textbf{Assumptions \& Simulation Substitutions:}\\
\vspace{-0.3cm}
\begin{itemize}
    \item \textbf{Debouncing:} The SimulIDE keypad component provides ideal, noise-free logic state transitions. It is assumed that the \texttt{Keypad.h} library's internal software debouncing routines are sufficient for a physical implementation.
    \item \textbf{Hardware Expansion \& Pin Constraints:} To preserve the hardware serial pins (D0, D1) for the printer interface (PC terminal), the keypad mapping was purposefully shifted to D4 - D13.
\end{itemize}

% --- EXPERIMENT 2 SCHEMATIC & IMAGE ---
\begin{figure}[h!]
    % --- LEFT COLUMN: CircuiTikZ Schematic (Aligned Left) ---
    \begin{minipage}[t]{0.48\textwidth}
        \raggedright
        \begin{circuitikz}[line width=0.8pt, font=\sffamily, scale=0.6, transform shape]
            % Arduino Box
            \node[draw, thick, rounded corners, minimum width=4cm, minimum height=8cm, align=center] (uno) at (0,0) {Arduino Uno\\[2mm]\normalsize Calculator};
            
            % Keypad
            \node[draw, thick, minimum width=2.5cm, minimum height=4cm, align=center] (kp) at (-5.5, 1) {\textbf{6$\times$4 Keypad}\\[2mm]\footnotesize Rows: D13--D8\\[1mm]\footnotesize Cols: D7--D4};
            \draw[<->, thick] (kp.east) -- ($(uno.west) + (0, 1)$) node[midway, above, font=\scriptsize] {D4--D13};
            
            % LCD
            \node[draw, thick, minimum width=3.2cm, minimum height=2cm, align=center] (lcd) at (5.5, 1.5) {\textbf{16$\times$2 LCD}\\[1mm]\footnotesize RS, EN, D4--D7};
            \draw[->, thick] ($(uno.east) + (0, 1.5)$) -- (lcd.west) node[midway, above, font=\scriptsize] {A0--A5};
            \draw (lcd.south) -- ++(0,-0.5) node[ground] {RW $\to$ GND};

            % Printer Terminal
            \node[draw, thick, minimum width=3.2cm, minimum height=1.5cm, align=center] (term) at (5.5, -2) {\textbf{PC Terminal}\\[1mm]\footnotesize Virtual Printer};
            \draw[->, thick] ($(uno.east) + (0, -2)$) -- (term.west) node[midway, above, font=\scriptsize] {TX/RX (D1, D0)};
        \end{circuitikz}
        \caption{SimulIDE Circuit Schematic}
        \label{fig:exp2_circuit}
    \end{minipage}%
    \hfill % Maximizes empty space between columns
    % --- RIGHT COLUMN: Included Image (Aligned Right) ---
    \begin{minipage}[t]{0.48\textwidth}
        \raggedleft
        % Replace 'simul_exp2.png' with the exact filename uploaded to Overleaf
        \includegraphics[width=0.95\linewidth]{simul_exp2.png} 
        \caption{Simulation}
        \label{fig:exp2_image}
    \end{minipage}
\end{figure}

\subsubsection*{Going Further: Printer Interface, History, and Digi-Lock}
\begin{itemize}
    \item \textbf{History \& Printing:} A 5-element circular string array (ring buffer) maintains the session history. A user can press 'H' to navigate past calculations using '+' and '-', and restore them to the active display with '='. Simultaneously, every evaluated transaction is time-stamped via \texttt{millis()} and logged to the Serial PC Terminal, acting as the hard-copy printer interface.
    \item \textbf{Postfix Notation Improvement:} While the current recursive descent parser utilizes standard infix notation, converting inputs to postfix notation (Reverse Polish Notation) via the Shunting-Yard algorithm would be a highly efficient future improvement, bypassing complex recursion for a simple LIFO stack evaluation.
    \item \textbf{Digi-Lock System:} The keypad multiplexing architecture can be abstracted and repurposed for the Digi-Lock module. Rather than mathematical parsing, the state machine would compare an input buffer against an array of three authorized alphanumeric strings, granting access only upon a verified match.
\end{itemize}

\newpage

% ==========================================
% APPENDIX SECTION
% ==========================================
\appendix
\section{Arduino Source Codes}


\subsection{Experiment 0: LED Flasher}

The following source code continuously toggles digital pin 13 to control the LED state.



\begin{lstlisting}[caption=Arduino Firmware for Experiment 0]
void setup() {
  pinMode(13, OUTPUT);
}

void loop() {
  digitalWrite(13, HIGH); 
  delay(1000);
  digitalWrite(13, LOW);
  delay(1000);
}
\end{lstlisting}



\subsection{Experiment 1: Temperature Controller Firmware}

The following source code implements the temperature control logic and push-button manual override for Experiment 1.



\begin{lstlisting}[caption=Arduino Firmware for Experiment 1]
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
\end{lstlisting}

\subsection{Experiment 2: Basic Calculator (FSM Implementation)}
The following code acts as the foundational baseline, executing operations directly using a 3-state Finite State Machine.

\begin{lstlisting}[caption=Arduino Firmware for Basic Calculator]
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
\end{lstlisting}

\subsection{Experiment 2: Advanced Calculator (Recursive Descent Parser)}
The following source code replaces the FSM with a recursive descent parser to handle BODMAS/DMAS, history logging, and the virtual printer interface.

\begin{lstlisting}[caption=Arduino Firmware for Advanced Calculator]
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
\end{lstlisting}
\end{document}
```
