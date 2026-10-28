#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

// Replace with your receiver ESP32's exact MAC address
uint8_t receiverAddress[] = {0xE8, 0xF6, 0x0A, 0xD2, 0xDF, 0xF4};

typedef struct struct_message {
  bool triggered;
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void setup() {
  Serial.begin(115200);

  // USB CDC delay for ESP32-S3 boards
  delay(1500);

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Clear and configure peer info structure
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  // Add peer
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  // Set payload to true (turn on)
  myData.triggered = true;

  // Send the trigger command once
  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *)&myData, sizeof(myData));

  if (result == ESP_OK) {
    Serial.println("Turn ON signal sent successfully!");
  } else {
    Serial.println("Error sending data");
  }
}

void loop() {
  // Empty - triggers once on startup
}