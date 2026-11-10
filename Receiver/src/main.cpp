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
#define CLK_PIN 18
#define DIO_PIN 19

TM1637Display display(CLK_PIN, DIO_PIN);

unsigned long elapsedTime;
bool gateTriggered = false;

void updateStopwatchDisplay(int msElapsed);

void onReceive(const uint8_t *mac, const uint8_t *data, int len) 
{
  gateTriggered = data[0];
  neopixelWrite(LED_PIN, 0, 255, 0);
  Serial.println("Second Gate Triggered.");
}

void setup() 
{
  // setup ESP32-NOW
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);

  pinMode(IR_PIN, INPUT); // setup pin laser pin

  // setup display
  display.setBrightness(5);
  display.clear();

  updateStopwatchDisplay(0);
}

void loop() 
{ 
  // gate broken
  if (digitalRead(IR_PIN) == LOW) 
  {
    elapsedTime = millis(); // save start time
    while (!gateTriggered){}; // wait until 2nd gate broken
    elapsedTime = (millis() - elapsedTime); // calculate elapsed time (in ms)
    neopixelWrite(LED_PIN, 255, 0, 0);
    gateTriggered = false; // reset 2nd gate
    Serial.printf("Split time was %lu ms.\n", elapsedTime);
    updateStopwatchDisplay(elapsedTime);

    delay(1000);
    neopixelWrite(LED_PIN, 0, 0, 0);
  } 
}

// displays times on digital clock display in seconds.milliseconds
void updateStopwatchDisplay(int msElapsed) {
  int seconds = msElapsed / 1000;

  if (!(seconds > 99))
  {
    int milliseconds = msElapsed % 1000;
    int displayValue = (seconds * 100) + milliseconds;
    display.showNumberDecEx(displayValue, 0x20, true); 
  }
  else
  {
    // overflow
    Serial.println("Overflow! The car was too slow! Time greater than 99 seconds can't be shown on display!");
    display.showNumberDecEx(9999, 0x20, true);
  }
}