#include <Arduino.h>
#include <TM1637Display.h>

#define CLK D5  // GPIO14
#define DIO D6  // GPIO12
#define TRIGGER_PIN D7 // GPIO13 - The pin we will "short" to GND

TM1637Display display(CLK, DIO);

int totalSeconds = 0; 
unsigned long lastUpdateTime = 0;
bool timerRunning = false;

void updateStopwatchDisplay(int);

void setup() {
  display.setBrightness(5);
  display.clear();
  
  // INPUT_PULLUP holds the pin at 3.3V. 
  // Shorting this pin to GND will pull it to 0V (LOW).
  pinMode(TRIGGER_PIN, INPUT_PULLUP);
  
  // Show 00:00 waiting for the trigger
  updateStopwatchDisplay(0);
}

void loop() {
  // Read the status of our trigger pin
  int pinState = digitalRead(TRIGGER_PIN);

  // If the pin is shorted to GND, it reads LOW
  if (pinState == LOW && !timerRunning) {
    timerRunning = true;
    lastUpdateTime = millis(); // Start the clock baseline
  }

  // If the timer has been triggered, start counting up
  if (timerRunning) {
    if (millis() - lastUpdateTime >= 1000) {
      lastUpdateTime += 1000; // Move baseline forward by exactly 1 second
      totalSeconds++;
      updateStopwatchDisplay(totalSeconds);
    }
  }
}

void updateStopwatchDisplay(int secondsElapsed) {
  int minutes = secondsElapsed / 60;
  int seconds = secondsElapsed % 60;
  int displayValue = (minutes * 100) + seconds;
  display.showNumberDecEx(displayValue, 0x40, true); 
}
