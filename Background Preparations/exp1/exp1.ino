#include <LiquidCrystal.h>
#include <DHT.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int heaterPin = 6;
const int ledPin = 10;
const int dcFanPin = 9;
const int tempSensorPin = 7;
const int buttonPin = 8;


const float highTempLimit = 35.0;
const float lowTempLimit = 20.0;

#define DHTTYPE DHT22
DHT dht(tempSensorPin, DHTTYPE);

void setup() {
  // Do NOT use Serial.begin() in this setup, as it will interfere 
  // with ledPin (TX) and dcFanPin (RX) on pins 1 and 0.
  
  pinMode(heaterPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(dcFanPin, OUTPUT);
  pinMode(buttonPin, INPUT); // Use INPUT_PULLUP if no external resistor is wired
  
  lcd.begin(16, 2);
  dht.begin();
  
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Read temperature as Celsius
  float t = dht.readTemperature();

  // Error handling
  if (isnan(t)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    return;
  }

  // Display temperature
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(t, 1);
  lcd.print(" C  ");

  // Control Logic
  if (t > highTempLimit) {
    // Exceeds upper threshold: Turn on cooling and indicator
    digitalWrite(ledPin, HIGH);
    digitalWrite(dcFanPin, HIGH);
    digitalWrite(heaterPin, LOW);
    
    lcd.setCursor(0, 1);
    lcd.print("Status: COOLING ");
  } 
  else if (t < lowTempLimit) {
    // Falls below lower threshold: Turn on heating
    digitalWrite(ledPin, LOW);
    digitalWrite(dcFanPin, LOW);
    digitalWrite(heaterPin, HIGH);
    
    lcd.setCursor(0, 1);
    lcd.print("Status: HEATING ");
  } 
  else {
    // In the "Goldilocks" zone (between 20.0 and 35.0)
    digitalWrite(ledPin, LOW);
    digitalWrite(dcFanPin, LOW);
    digitalWrite(heaterPin, LOW);
    
    lcd.setCursor(0, 1);
    lcd.print("Status: NORMAL  ");
  }

  delay(300); 
}