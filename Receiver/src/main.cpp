/*
  Rui Santos
  Complete project details at https://RandomNerdTutorials.com/esp-now-esp32-arduino-ide/
  
  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files.
  
  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.
*/

// v1: wait until a interrupt is received from the other board and then light up an LED

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

// LED Positive Pin Location
// connect positive to this pin, negative to ground
const uint8_t digitalPin = 13;

// Structure example to receive data
// Must match the sender structure
typedef struct struct_message {
    bool triggered;
} struct_message;

// Create a struct_message called myData
struct_message myData;

// prototypes
void toggleLight(bool status);
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len);
 
void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  // setup pin
  pinMode(digitalPin, OUTPUT);
  
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {

}

// callback function that will be executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Bytes received: ");
  Serial.println(len);
  Serial.print("Bool: ");
  Serial.println(myData.triggered);
  Serial.println();
  
  toggleLight(myData.triggered);
}

void toggleLight(bool status)
{
  // turn pin on if signal is true
  if (status == true)
  {
    Serial.println("Attempting to turn LED on...");
    digitalWrite(digitalPin, HIGH);
  }
  // turn pin off if signal isn't true (false)
  else
  {
    Serial.println("Attempting to turn LED off...");
    digitalWrite(digitalPin, LOW);
  }
}