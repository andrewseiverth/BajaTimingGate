// ESP32-S3 ESP-NOW Transmitter: laser beam broken triggers the receiver's LED on, beam connected LED off.
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

#define PIN 47 // infrared signal pin

// RECEIVER's MAC address here
uint8_t receiverMac[] = {0xE8, 0xF6, 0x0A, 0xCE, 0x2A, 0xD0};

// track status of LED
// LED off at start
bool ledOn = false; 

void toggleLED(bool *ledOn);

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receiverMac, 6);
  esp_now_add_peer(&peer);

  pinMode(PIN, INPUT);
}

void loop() {
  // signal broke (laser triggered)
  if (digitalRead(PIN) == LOW) {
    if (ledOn == false)
    {
      toggleLED(&ledOn);
    }
    
  } 
  // laser no longer triggered
  else if (digitalRead(PIN) == HIGH) {
    if (ledOn == true)
    {
      toggleLED(&ledOn);
    }
  }
}

void toggleLED(bool *ledOn)
{
  *ledOn = !*ledOn;
  uint8_t data = *ledOn;
  esp_now_send(receiverMac, &data, 1);
  Serial.println(ledOn ? "Sent: ON" : "Sent: OFF");
}