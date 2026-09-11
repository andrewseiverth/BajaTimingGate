#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  pinMode(13, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(8, HIGH);  // Turn the LED on (5V)
  delay(1000);             // Wait for 1000 milliseconds (1 second)
  digitalWrite(8, LOW);   // Turn the LED off (0V)
  delay(1000); 
}

// put function definitions here: