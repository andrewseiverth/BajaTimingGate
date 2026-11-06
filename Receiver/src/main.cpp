// ESP32-S3 ESP-NOW Receiver: sets the onboard LED from the received byte.
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

#define LED_PIN 48  // onboard RGB LED: GPIO48 on DevKitC-1 v1.1

void onReceive(const uint8_t *mac, const uint8_t *data, int len) {
  bool on = data[0];
  neopixelWrite(LED_PIN, on ? 20 : 0, on ? 20 : 0, on ? 20 : 0);
  Serial.println(on ? "Received: ON" : "Received: OFF");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);
}

void loop() {}