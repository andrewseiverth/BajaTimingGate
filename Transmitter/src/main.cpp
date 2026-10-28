#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

// Make sure this matches your RECEIVER'S MAC address
uint8_t broadcastAddress[] = {0xE8, 0xF6, 0x0A, 0xD1, 0xCF, 0x7C};

typedef struct struct_message {
  bool triggered;
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void sendInterrupt(bool status) {
  myData.triggered = status;
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&myData, sizeof(myData));
  
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  } else {
    Serial.println("Error sending the data");
  }
}

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Last Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void setup() {
  Serial.begin(115200);
  delay(1500); // Allow USB-CDC to initialize

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  // Clear memory to prevent invalid garbage configurations
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.println("Transmitter ready. Starting test loop...");
}

void loop() {
  Serial.println("Attempting to turn light on...");
  sendInterrupt(true);
  delay(2000);

  Serial.println("Attempting to turn light off...");
  sendInterrupt(false);
  delay(2000);
}