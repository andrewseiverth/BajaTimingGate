// Script to find the MAC Address of an ESP32

#include <Arduino.h>
#include <WiFi.h>

void setup(){
  Serial.begin(115200); // start serial communication at 115,200 bit/sec

  WiFi.mode(WIFI_STA); // Wifi station mode (like normal device that connects to wifi network)

  Serial.print("[DEFAULT] ESP32 Board MAC Address: ");
  Serial.println(WiFi.macAddress());
}

void loop(){

}