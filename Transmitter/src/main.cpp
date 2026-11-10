// Slave/second gate
// When laser beam broken --> sends signal to master gate to stop time
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

#define IR_PIN 47 // infrared signal pin

// RECEIVER's MAC address here
uint8_t receiverMac[] = {0xE8, 0xF6, 0x0A, 0xCE, 0x2A, 0xD0};
uint8_t data = true; // data to send

void setup() 
{
  Serial.begin(115200);

  // ESP32-NOW setup
  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receiverMac, 6);
  esp_now_add_peer(&peer);

  pinMode(IR_PIN, INPUT); // setup pin laser pin
}

void loop() 
{
  // signal broke (laser triggered)
  if (digitalRead(IR_PIN) == LOW) {
    esp_now_send(receiverMac, &data, 1); // send trigger signal to other board
    Serial.println("Gate Triggered");
  } 
}