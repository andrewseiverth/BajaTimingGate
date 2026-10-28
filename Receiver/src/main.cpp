#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

const uint8_t digitalPin = 13; // Connect LED + resistor here

typedef struct struct_message {
    bool triggered;
} struct_message;

struct_message myData;

void toggleLight(bool status) {
  if (status) {
    Serial.println("Attempting to turn LED on...");
    digitalWrite(digitalPin, HIGH);
  } else {
    Serial.println("Attempting to turn LED off...");
    digitalWrite(digitalPin, LOW);
  }
}

// Universal callback for Core v2 and Core v3+
#if ESP_ARDUINO_VERSION_MAJOR >= 3
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
#else
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
#endif
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.printf("Bytes received: %d | Bool: %d\n", len, myData.triggered);
  toggleLight(myData.triggered);
}

void setup() {
  Serial.begin(115200);
  delay(1500); // Allow USB-CDC to initialize

  pinMode(digitalPin, OUTPUT);
  digitalWrite(digitalPin, LOW);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("Receiver ready and waiting...");
}

void loop() {
  // Free for background tasks
}