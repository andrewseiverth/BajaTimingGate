/*
* Master Gate
* Starts timer when gate triggered
* Stops when receives stop signal from slave gate (transmitter)
*/

// ESP32-S3 ESP-NOW Receiver: sets the onboard LED from the received byte.
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <time.h>
#include <TM1637Display.h>

#define IR_PIN 47 // infrared signal pin
#define LED_PIN 48  // onboard RGB LED: GPIO48 on DevKitC-1 v1.1
// Define TM1637 connection pins
#define CLK_PIN 36
#define DIO_PIN 35

#define TI_PIN 17 // test input pin, alternative to second gate

TM1637Display display(CLK_PIN, DIO_PIN);

unsigned long elapsedTime;
bool gateTriggered = false;

void onReceive(const uint8_t *mac, const uint8_t *data, int len) 
{
  gateTriggered = data[0];
  Serial.println("Second Gate Triggered.");
  gateTriggered = true;
}

void setup() 
{
  // setup ESP32-NOW
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);

  pinMode(IR_PIN, INPUT); // setup pin laser pin
  pinMode(TI_PIN, INPUT); // setup test input pin

  // setup display
  display.setBrightness(5);
  display.clear();

  display.showNumberDecEx(0, 0x20, true);
}

void loop() 
{ 
  Serial.println("Waiting for gate to trigger...");
  // gate broken
  if (digitalRead(IR_PIN) == HIGH) // should be LOW
  {
    elapsedTime = millis(); // save start time
    neopixelWrite(LED_PIN, 0, 255, 0);
    Serial.println("First gate triggered! Starting timer!");
    /*
    while (!gateTriggered){
      delay(1); // stop ESP32 from bugging out. fix wait logic later
    } // wait until 2nd gate broken
    */
    
    while (digitalRead(TI_PIN) == LOW)
    {
      display.showNumberDecEx((millis() - elapsedTime)/10, 0x20, true);
      delay(1); // stop ESP32 from bugging out. fix wait logic later
    } // wait until 2nd gate broken

    elapsedTime = (millis() - elapsedTime); // calculate elapsed time (in ms)
    neopixelWrite(LED_PIN, 255, 0, 0);
    Serial.printf("Split time was %lu ms.\n", elapsedTime);

    if (elapsedTime <= 9999) // less than max number of seconds
    {
      display.showNumberDecEx(elapsedTime/10, 0x40, true);
    }
    else
    {
      // overflow
      Serial.println("Overflow! The car was too slow! Time greater than 99 seconds can't be shown on display!");
      display.showNumberDecEx(9999, 0x40, true);
    }
    
    delay(1000); //debounce sorta
    gateTriggered = false; // reset 2nd gate
    neopixelWrite(LED_PIN, 0, 0, 0);
  } 
}