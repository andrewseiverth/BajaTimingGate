#include <Arduino.h>
#include <TM1637Display.h>

const byte CLK = 2;
const byte DIO = 3;

TM1637Display display(CLK, DIO);

// put function declarations here:

void setup() {
  // put your setup code here, to run once:

  display.setBrightness(3);
}

void loop() {
  // put your main code here, to run repeatedly:
  int n = 0;
  
  while(true) {
    display.showNumberDec(n);

    n++;
    delay(1000);
  }
  
}

// put function definitions here: