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
  num1 = "";
  num2 = "";
  currentOperator = ' ';
  currentState = GET_NUM1;
  lcd.clear();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    // Handle state resets if we are showing a result and user types a new key
    if (currentState == SHOW_RESULT) {
      resetCalculator();
    }

    // STATE 1: Gathering the first number
    if (currentState == GET_NUM1) {
      if (isOperator(key) && num1.length() > 0) {
        currentOperator = key;
        lcd.print(key);
        currentState = GET_NUM2;
      } else if (key != '=' && !isOperator(key)) {
        num1 += key;
        lcd.print(key);
      }
    }
    
    // STATE 2: Gathering the second number
    else if (currentState == GET_NUM2) {
      if (key == '=') {
        lcd.print(key);
        lcd.setCursor(0, 1); // Move to second line for the answer
        
        // Parse the strings to floats and calculate
        float val1 = num1.toFloat();
        float val2 = num2.toFloat();
        float result = 0.0;

        if (currentOperator == '+') result = val1 + val2;
        else if (currentOperator == '-') result = val1 - val2;
        else if (currentOperator == '*') result = val1 * val2;
        else if (currentOperator == '/') {
          if (val2 == 0) {
            lcd.print("Div by Zero!");
            currentState = SHOW_RESULT;
            return;
          }
          result = val1 / val2;
        }
        
        lcd.print(result);
        currentState = SHOW_RESULT;
      } 
      else if (!isOperator(key) && key != '=') {
        num2 += key;
        lcd.print(key);
      }
    }
  }
}