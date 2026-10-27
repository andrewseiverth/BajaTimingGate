#include <Arduino.h>
#include <WiFi.h>

void printFormattedMac() {
  uint8_t mac[6];
  WiFi.macAddress(mac); // Fills the array with raw MAC bytes

  Serial.print("uint8_t broadcastAddress[] = {");
  for (int i = 0; i < 6; i++) {
    Serial.printf("0x%02X", mac[i]);
    if (i < 5) {
      Serial.print(", ");
    }
  }
  Serial.println("};");
}

void setup() {
  Serial.begin(115200);

  // USB CDC delay for ESP32-S3 boards
  delay(1500);
  while (!Serial && millis() < 5000);

  WiFi.mode(WIFI_STA);
  delay(100);

  Serial.println("\n--- Copy and Paste for ESP-NOW ---");
  printFormattedMac();
}

void loop() {
  // Nothing needed in loop
}