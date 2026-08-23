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
    // Force all outputs off
    digitalWrite(heaterPin, LOW);
    digitalWrite(dcFanPin, LOW);
    digitalWrite(coolingLedPin, LOW);
    
    // Display override status
    lcd.setCursor(0, 0);
    lcd.print("System OFF      ");
    lcd.setCursor(0, 1);
    lcd.print("Override Active ");
    
    // Skip the rest of the loop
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
    // Falls below lower threshold
    digitalWrite(coolingLedPin, LOW);
    digitalWrite(dcFanPin, LOW);
    digitalWrite(heaterPin, HIGH); // Turns on both Heater and Heating LED
    
    lcd.setCursor(0, 1);
    lcd.print("Status: HEATING ");
  } 
  else {
    // Normal range
    digitalWrite(coolingLedPin, LOW);
    digitalWrite(dcFanPin, LOW);
    digitalWrite(heaterPin, LOW);
    
    lcd.setCursor(0, 1);
    lcd.print("Status: NORMAL  ");
  }

  // Example button read logic (Active HIGH)
  if (digitalRead(buttonPin) == HIGH) {
    // Add any manual override or threshold adjustment logic here
  }

  delay(1000); 
}