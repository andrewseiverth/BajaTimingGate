// LED control webserver demo
// from https://www.oceanlabz.in/getting-started-with-esp32-wi-fi/#What_is_Access_Point_Mode

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>

// Access Point credentials
const char* ssid = "ESP32_Hotspot";
const char* password = "password";

WebServer server(80);

const int ledPin = 2;
bool ledState = LOW;

void handleRoot() {
  if (!LittleFS.exists("/index.html")) {
    server.send(404, "text/plain", "File Not Found. Did you upload the LittleFS filesystem image?");
    return;
  }

  File file = LittleFS.open("/index.html", "r");
  String html = file.readString();
  file.close();

  // Substitute the initial placeholder
  html.replace("%STATE%", ledState ? "ON" : "OFF");
  server.send(200, "text/html", html);
}

void handleLedOn() {
  digitalWrite(ledPin, HIGH);
  ledState = true;
  server.send(200, "text/plain", "ON");
}

void handleLedOff() {
  digitalWrite(ledPin, LOW);
  ledState = false;
  server.send(200, "text/plain", "OFF");
}

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState);

  // Initialize LittleFS
  if (!LittleFS.begin(true)) {
    Serial.println("An Error has occurred while mounting LittleFS");
    return;
  }

  // Start Access Point
  WiFi.softAP(ssid, password);
  Serial.println("Access Point Started");
  Serial.print("AP IP Address: ");
  Serial.println(WiFi.softAPIP()); // should be 192.168.1.4

  // Define server endpoints
  server.on("/", HTTP_GET, handleRoot);
  server.on("/led/on", HTTP_GET, handleLedOn);
  server.on("/led/off", HTTP_GET, handleLedOff);

  server.begin();
  Serial.println("HTTP Server started");
}

void loop() {
  server.handleClient();
}