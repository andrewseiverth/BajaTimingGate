/*
MAC Address 1: F4:CF:A2:6B:13:42
MAC Address 2: DC:4F:22:11:7A:58 (not needed)

2 sends data to receiver 1

plug into COM5, left port on my laptop
*/

#include <Arduino.h>
#include <espnow.h>
#include <ESP8266WiFi.h>

uint8_t broadcastAddress1[] = {0xF4,0xCF,0xA2,0x6B,0x13,0x42};
uint8_t broadcastAddress2[] = {0xDC,0x4F,0x22,0x11,0x7A,0x58};

typedef struct struct_message {
  char a[32];
  int b;
  float c;
} struct_message;

struct_message myData;

void OnDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Bytes received: ");
  Serial.println(len);
  Serial.print("Char: "); Serial.println(myData.a);
  Serial.print("Int: "); Serial.println(myData.b);
  Serial.print("Float: "); Serial.println(myData.c);
  Serial.println();
}

void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus) {
  Serial.print("Send Status: ");
  if (sendStatus == 0) {
    Serial.println("SUCCESS");
  } else {
    Serial.println("FAIL");
  }

  Serial.print("Destination: ");
  for (int i = 0; i < 6; i++) {
    Serial.printf("%02X", mac_addr[i]);
    if (i < 5)
      Serial.print(":");
  }
  Serial.println("\n");
}


void setup() { // FOR SENDER BOARD
  Serial.begin(9600);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  //wifi_set_channel(1);

  delay(1000);
  Serial.print("MAC Address: ");
  Serial.println(WiFi.macAddress());
  Serial.print("Channel: ");
  Serial.println(wifi_get_channel());

  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_register_send_cb(OnDataSent);

  int result = esp_now_add_peer(broadcastAddress1,ESP_NOW_ROLE_SLAVE,1,NULL,0);

  Serial.print("Add peer result: ");
  Serial.println(result);

  Serial.println("Transmitter ready");

}


void loop() { // only for sender
  strcpy(myData.a, "Hello from ESP8266 sender");
  myData.b = random(1, 20);
  myData.c = 1.2;

  Serial.print("Int: "); Serial.println(myData.b);
  // Send message via ESP-NOW
  esp_now_send(broadcastAddress1, (uint8_t *) &myData, sizeof(myData));
  
  delay(8000);

}