#include <Arduino.h>
#include <U8g2lib.h>

// ==========================================
// 1. PIN DEFINITIONS (Based on exp3.sim1)
// ==========================================
const int PWM_PIN  = 3;  // RC Filter output (NOTE: OCR2B targets Pin 3 in hardware)
const int SW0_PIN  = 2;  // Mode Switch 0
const int SW1_PIN  = 4;  // Mode Switch 1
const int FREQ_PIN = A0; // Frequency Potentiometer
const int AMP_PIN  = A1; // Amplitude Potentiometer

// Initialize the KS0108 GLCD using U8g2 Software Parallel Mode
U8G2_KS0108_128X64_1 u8g2(U8G2_R0, 6, 7, 8, 9, 10, 11, 12, 13, 5, A4, A2, A3, U8X8_PIN_NONE, U8X8_PIN_NONE);

// ==========================================
// 2. WAVEFORM LOOKUP TABLES (Triangle Removed)
// ==========================================
const uint8_t sineTable[256] = {
  128,131,134,137,140,143,146,149,152,155,158,162,165,167,170,173,
  176,179,182,185,188,190,193,196,198,201,203,206,208,211,213,215,
  218,220,222,224,226,228,230,232,234,235,237,238,240,241,243,244,
  245,246,248,249,250,250,251,252,253,253,254,254,254,255,255,255,
  255,255,255,255,254,254,254,253,253,252,251,250,250,249,248,246,
  245,244,243,241,240,238,237,235,234,232,230,228,226,224,222,220,
  218,215,213,211,208,206,203,201,198,196,193,190,188,185,182,179,
  176,173,170,167,165,162,158,155,152,149,146,143,140,137,134,131,
  128,124,121,118,115,112,109,106,103,100,97,93,90,88,85,82,
  79,76,73,70,67,65,62,59,57,54,52,49,47,44,42,40,
  37,35,33,31,29,27,25,23,21,20,18,17,15,14,12,11,
  10,9,7,6,5,5,4,3,2,2,1,1,1,0,0,0,
  0,0,0,0,1,1,1,2,2,3,4,5,5,6,7,9,
  10,11,12,14,15,17,18,20,21,23,25,27,29,31,33,35,
  37,40,42,44,47,49,52,54,57,59,62,65,67,70,73,76,
  79,82,85,88,90,93,97,100,103,106,109,112,115,118,121,124
};

// ==========================================
// 3. GLOBAL VARIABLES & ISR
// ==========================================
volatile uint16_t phaseAcc = 0;   
volatile uint16_t phaseInc = 1;   
volatile float amplitude = 1.0;   
volatile uint8_t mode = 0;        

ISR(TIMER2_OVF_vect) {
  phaseAcc += phaseInc;               
  uint8_t index = phaseAcc >> 8;      
  uint8_t rawValue = 0;

  if (mode == 0) { // Sine
    rawValue = sineTable[index];
  } else if (mode == 1) { // Triangle (Mathematical Evaluation)
    if (index < 128) {
      rawValue = index * 2; 
    } else {
      rawValue = 255 - ((index - 128) * 2);
    }
  } else { // PWM/Square
    rawValue = (index < 128) ? 255 : 0; 
  }

  int16_t scaledValue = ((rawValue - 128) * amplitude) + 128;
  OCR2B = constrain(scaledValue, 0, 255);
}

// ==========================================
// 4. MAIN SETUP & LOOP
// ==========================================
void setup() {
  pinMode(PWM_PIN, OUTPUT);
  pinMode(SW0_PIN, INPUT_PULLUP);
  pinMode(SW1_PIN, INPUT_PULLUP);
  
  u8g2.begin(); 

  TCCR2A = _BV(COM2B1) | _BV(WGM21) | _BV(WGM20);
  TCCR2B = _BV(CS20);
  TIMSK2 = _BV(TOIE2);
}

void loop() {
  int freqRaw = analogRead(FREQ_PIN);
  int ampRaw = analogRead(AMP_PIN);
  
  bool s0 = !digitalRead(SW0_PIN); 
  bool s1 = !digitalRead(SW1_PIN); 

  if (!s1 && s0) mode = 0;       
  else if (s1 && !s0) mode = 1;  
  else mode = 2;                 

  noInterrupts();
  phaseInc = map(freqRaw, 0, 1023, 10, 500); 
  amplitude = ampRaw / 1023.0; 
  interrupts();

  drawScreen();
  delay(50); 
}

void drawScreen() {
  u8g2.firstPage();
  do {
    u8g2.drawHLine(0, 32, 128); 
    u8g2.drawVLine(64, 0, 64);  
    
    for (int x = 0; x < 128; x++) {
      uint8_t lutIndex = (x * 4) % 256; 
      uint8_t rawY = 0;
      
      if (mode == 0) {
        rawY = sineTable[lutIndex];
      } else if (mode == 1) { // Triangle (Mathematical Evaluation)
        if (lutIndex < 128) {
          rawY = lutIndex * 2;
        } else {
          rawY = 255 - ((lutIndex - 128) * 2);
        }
      } else {
        rawY = (lutIndex < 128) ? 255 : 0;
      }
      
      float scaledY = ((rawY - 128) * amplitude);
      int finalY = 32 - (int)(scaledY / 4); 
      
      u8g2.drawPixel(x, constrain(finalY, 0, 63));
    }
  } while ( u8g2.nextPage() );
}