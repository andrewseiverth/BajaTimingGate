/*
MAC Address 1: F4:CF:A2:6B:13:42
MAC Address 2: DC:4F:22:11:7A:58 (not needed)

2 sends data to receiver 1

plug into COM5, left port on my laptop
*/

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <espnow.h>

uint8_t broadcastAddress1[] = {0xF4, 0xCF, 0xA2, 0x6B, 0x13, 0x42};
uint8_t broadcastAddress2[] = {0xDC, 0x4F, 0x22, 0x11, 0x7A, 0x58};

typedef struct struct_message {
  uint8_t stage;  // 0 for not on, 4 for finished ping establishment
  uint32_t ping;
  char a[16];
  int b;
  float c;
} struct_message;

struct_message data{.stage = 0, .ping = 0};

void OnDataSent(uint8_t* mac_addr, uint8_t sendStatus) {
  if (data.stage == 4) {
    Serial.print("Send Status: ");
    if (sendStatus == 0) {
      Serial.println("SUCCESS");
    } else {
      Serial.println("FAIL");
    }

    Serial.print("Destination: ");
    for (int i = 0; i < 6; i++) {
      Serial.printf("%02X", mac_addr[i]);
      if (i < 5) Serial.print(":");
    }
    Serial.println("\n");
  }
}

void OnDataRecv(uint8_t* mac, uint8_t* incomingData, uint8_t len) {
  memcpy(&data, incomingData, sizeof(data));

  Serial.print("Sender: ");
  for (int i = 0; i < 6; i++) {
    if (mac[i] < 16) Serial.print("0");
    Serial.print(mac[i], HEX);
    if (i < 5) Serial.print(":");
  }
  Serial.println();

  Serial.print("Bytes received: ");
  Serial.println(len);
  Serial.print("Stage: ");
  Serial.println(data.stage);
  Serial.println();
}

void setup() {  // FOR SENDER BOARD
  Serial.begin(9600);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // wifi_set_channel(1);

  delay(1000);
  Serial.print("MAC Address: ");
  Serial.println(WiFi.macAddress());
  Serial.print("Channel: ");
  Serial.println(wifi_get_channel());

  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_COMBO);
  esp_now_register_send_cb(OnDataSent);
  esp_now_register_recv_cb(OnDataRecv);

  int result =
      esp_now_add_peer(broadcastAddress1, ESP_NOW_ROLE_COMBO, 1, NULL, 0);

  Serial.print("Add peer result: ");
  Serial.println(result);

  Serial.println("Transmitter ready");

  data.stage = 1;
  while (data.stage != 2) {
    esp_now_send(broadcastAddress1, (uint8_t*)&data, sizeof(data));
    delay(10);
  }
  data.stage = 3;
  esp_now_send(broadcastAddress1, (uint8_t*)&data, sizeof(data));
  while (data.stage != 4) {
    esp_yield();
  }
}

void loop() {  // only for sender
  strcpy(data.a, "Hi from board 2");
  data.b = random(1, 20);
  data.c = 1.2;

  Serial.print("Int: ");
  Serial.println(data.b);
  // Send message via ESP-NOW
  esp_now_send(broadcastAddress1, (uint8_t*)&data, sizeof(data));

  delay(5000);
}