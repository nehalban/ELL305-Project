#include <Keypad.h>
#include <LiquidCrystal.h>

// LCD Initialization
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

// 6x4 Keypad Setup
const byte ROWS = 6;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'S', 'V', 'C', 'A'}, // S: Square, V: Root, C: Backspace, A: All Clear
  {'(', ')', '%', 'H'},
  {'7', '8', '9', '/'},
  {'4', '5', '6', '*'},
  {'1', '2', '3', '-'},
  {'0', '.', '=', '+'}
};
byte rowPins[ROWS] = {4, 5, 6, 7, 8, 9};
byte colPins[COLS] = {13,12, 11, 10};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Global State
String inputBuffer = "";
String history[5];
int histCount = 0;
int histViewIndex = -1;
bool inHistoryMode = false;

// Parser State
int pos = -1, ch;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600); // Printer Interface on pins 0 & 1
  lcd.print("Ready...");
  delay(1000);
  lcd.clear();
}

void loop() {
  char key = keypad.getKey();
  
  if (key) {
    if (inHistoryMode) {
      handleHistoryMode(key);
    } else {
      handleCalculatorMode(key);
    }
  }
}

// --- Mode Handlers ---

void handleCalculatorMode(char key) {
  if (key == 'H') {
    inHistoryMode = true;
    histViewIndex = histCount - 1;
    displayHistory();
    return;
  }
  
  if (key == 'A') {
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

  if (key == '+') { // Move forward in time
    if (histViewIndex < histCount - 1) histViewIndex++;
    displayHistory();
  } else if (key == '-') { // Move backward in time
    if (histViewIndex > 0) histViewIndex--;
    displayHistory();
  } else if (key == '=') {
    inputBuffer = history[histViewIndex]; // Restore equation
    inHistoryMode = false;
    updateDisplay();
  }
}

// --- Core Logic & Printer ---

void evaluateAndLog() {
  pos = -1;
  nextChar();
  float result = parseExpression();
  
  // Format for LCD and History
  String formattedResult = String(result, 4); // 4 decimal precision
  String logEntry = inputBuffer + "=" + formattedResult;
  
  // Printer Interface (Ex 1.b)
  unsigned long timestamp = millis();
  Serial.print("[");
  Serial.print(timestamp);
  Serial.print(" ms] TXN: ");
  Serial.println(logEntry);

  // Update History Ring Buffer (Ex 2)
  if (histCount < 5) {
    history[histCount++] = logEntry;
  } else {
    for (int i = 0; i < 4; i++) history[i] = history[i+1];
    history[4] = logEntry;
  }

  // Update LCD
  lcd.setCursor(0, 1);
  lcd.print("= ");
  lcd.print(formattedResult);
  inputBuffer = formattedResult; // Allow chained calculations
}

void updateDisplay() {
  lcd.clear();
  if (inputBuffer.length() > 16) {
    lcd.print(inputBuffer.substring(inputBuffer.length() - 16));
  } else {
    lcd.print(inputBuffer);
  }
}

void displayHistory() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("HIST (");
  lcd.print(histViewIndex + 1);
  lcd.print("/");
  lcd.print(histCount);
  lcd.print(")");
  
  if (histCount > 0) {
    lcd.setCursor(0, 1);
    lcd.print(history[histViewIndex].substring(0, 16));
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Empty");
  }
}

// --- Recursive Descent Parser (BODMAS / DMAS) ---

void nextChar() {
  ch = (++pos < inputBuffer.length()) ? inputBuffer[pos] : -1;
}

bool eat(int charToEat) {
  while (ch == ' ') nextChar();
  if (ch == charToEat) {
    nextChar();
    return true;
  }
  return false;
}

float parseExpression() {
  float x = parseTerm();
  for (;;) {
    if      (eat('+')) x += parseTerm(); // Addition
    else if (eat('-')) x -= parseTerm(); // Subtraction
    else return x;
  }
}

float parseTerm() {
  float x = parseFactor();
  for (;;) {
    if      (eat('*')) x *= parseFactor(); // Multiplication
    else if (eat('/')) x /= parseFactor(); // Division
    else return x;
  }
}

float parseFactor() {
  if (eat('+')) return parseFactor(); // Unary plus
  if (eat('-')) return -parseFactor(); // Unary minus

  float x;
  int startPos = pos;
  
  if (eat('(')) { // Parentheses
    x = parseExpression();
    eat(')');
  } else if (eat('V')) { // Square Root
    x = sqrt(parseFactor());
  } else if ((ch >= '0' && ch <= '9') || ch == '.') { // Numbers
    while ((ch >= '0' && ch <= '9') || ch == '.') nextChar();
    x = inputBuffer.substring(startPos, pos).toFloat();
  } else {
    x = 0; // Fallback
  }

  // --- POSTFIX OPERATORS ---
  if (eat('%')) x = x / 100.0;
  if (eat('S')) x = x * x;
  
  return x;
}