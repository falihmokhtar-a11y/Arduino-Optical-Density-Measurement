#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <math.h>

// --- Display Configuration ---
#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 128
#define i2c_Address 0x3c

// Initialize SH1107 OLED display using I2C
Adafruit_SH1107 display = Adafruit_SH1107(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1, 1000000, 100000);

// --- Hardware Pin definitions ---
#define BUTTON_PIN 3
#define LED_PIN 2
#define SENSOR_PIN A0

// --- Global Variables & State Management ---
bool lastButtonState = HIGH;      // Tracks the previous button state to detect state changes
unsigned long lastClickTime = 0;  // Stores the timestamp of the last valid button press for debouncing

int reference = 0;                // Stores the baseline analog value (blank/water control sample)
bool hasReference = false;        // Flag tracking whether the system has been calibrated

// Pre-allocated fixed memory buffers instead of using unpredictable Strings.
// This prevents dynamic memory allocation and heap fragmentation, ensuring long-term stability.
char displayBuffer[64];

// --- Function Prototypes ---
void getReference();
float calculateOD(int value);
void updateDisplay(const char* text, int textSize); 
void setLed(bool onOff);

void setup() {  
  // configure hardware pins
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(SENSOR_PIN, INPUT);

  // visual hardware self test
  setLed(true);
  delay(500);
  setLed(false);
  
  // Prevent I2C hardware freezes. 
  // If the display glitches or hardware disconnects, timeout after 3ms instead of locking up the CPU forever.
  Wire.begin();
  Wire.setWireTimeout(3000, true); 
  
  // Initialize OLED
  display.begin(i2c_Address, true);
  display.clearDisplay();
  display.display(); 
  delay(50); 
  
  display.setRotation(1);
  display.setTextColor(SH110X_WHITE);
  
  updateDisplay("OD Messung bereit...\nBitte Referenz\nmessen (Taste)", 1);
}

void loop() {
  bool currentButtonReading = digitalRead(BUTTON_PIN);

  if (currentButtonReading == LOW && lastButtonState == HIGH) {
    
    // Software debounce window
    if (millis() - lastClickTime > 200) { 
      lastClickTime = millis(); 

      if (!hasReference) {
        getReference();
      } else {
        // Measurement phase
        setLed(true);
        delay(50);
        int measurement = analogRead(SENSOR_PIN);
        setLed(false);
        
        // Process raw data into optical density
        float od = calculateOD(measurement);

        // Memory-safe string formatting using snprintf (No String heap fragmentation)
        // dtostrf converts float 'od' to safe char array because snprintf doesn't support %f on standard Arduino
        char odStr[8];
        dtostrf(od, 5, 3, odStr); 
        
        snprintf(displayBuffer, sizeof(displayBuffer), "Akt: %d\nOD: %s", measurement, odStr);
        
        updateDisplay(displayBuffer, 2);
      }
    }
  }

  lastButtonState = currentButtonReading;
}


/**
 * Establishes the baseline reference value (100% Light Transmittance)
 * by taking an average of multiple samples.
 */
void getReference() {
  updateDisplay("Kalibriere...", 1);
  
  setLed(true);  
  delay(400); 
  
  long sum = 0;
  const int samples = 20;
  for(int i = 0; i < samples; i++) {
    sum += analogRead(SENSOR_PIN);
    delay(10);
  }
  reference = sum / samples;
  
  setLed(false); 
  hasReference = true;

  snprintf(displayBuffer, sizeof(displayBuffer), "Ref OK: %d\nNaechster Druck\nmisst OD.", reference);
  updateDisplay(displayBuffer, 1);
}

/**
 * Calculates the Optical Density (OD) using the Beer-Lambert law principle.
 * Formula: OD = log10(Reference_Intensity / Sample_Intensity)
 * * @param value The raw analog read value from the current sample.
 * @return The calculated OD value as a float.
 */
float calculateOD(int value) {
  // Edge Case 1: Avoid division by zero or negative mathematical impossibilities if sensor is completely dark
  if (value <= 0) return 9.999;
  // Edge Case 2: If sample transmits equal or more light than reference, OD is functionally 0 (cannot be negative)
  if (value >= reference) return 0.0; 
  return log10((float)reference / (float)value);
}

/**
 * Handles rendering text to the physical hardware display safely using pointers.
 * * @param text Pointer to a null-terminated character array.
 * @param textSize Font scaling multiplier integer.
 */
void updateDisplay(const char* text, int textSize) {
  display.clearDisplay();
  display.display(); // Clear hardware memory and driver canvas to prevent ghosting artifacts

  display.setTextSize(textSize);
  display.setCursor(0, 30); 
  display.println(text);

  display.display(); // Push raw frame buffer to the screen controller hardware
}

/**
 * Utility helper to toggle the excitation LED.
 * * @param onOff High/Low state Boolean.
 */
void setLed(bool onOff) {
  digitalWrite(LED_PIN, onOff);
}
