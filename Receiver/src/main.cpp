#include <Arduino.h>

#define LED 13

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  digitalWrite(LED, HIGH);   // Turn the LED on
  delay(1000);               // Wait for 1 second (1000 ms)
  digitalWrite(LED, LOW);    // Turn the LED off
  delay(1000);               // Wait for 1 second
}