#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Access point settings. Password must be at least 8 characters,
// or set it to nullptr for an open network.
const char *AP_SSID = "ESP32-S3-AP";
const char *AP_PASSWORD = "esp32pass123";

WebServer server(80);

void handleRoot() {
  String html =
      "<!DOCTYPE html><html><head>"
      "<meta name='viewport' content='width=device-width, initial-scale=1'>"
      "<title>ESP32-S3</title>"
      "<style>"
      "body{font-family:sans-serif;max-width:480px;margin:40px auto;padding:0 16px}"
      "h1{margin-bottom:4px}"
      "</style></head><body>"
      "<h1>Hello from the ESP32-S3!</h1>"
      "<p>This page is served by the board's own Wi-Fi network.</p>"
      "<p>Uptime: " + String(millis() / 1000) + " s</p>"
      "<p>Connected clients: " + String(WiFi.softAPgetStationNum()) + "</p>"
      "<p>Free heap: " + String(ESP.getFreeHeap()) + " bytes</p>"
      "</body></html>";
  server.send(200, "text/html", html);
}

void handleNotFound() {
  server.send(404, "text/plain", "404: Not found");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Hello!");

  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(AP_SSID, AP_PASSWORD)) {
    Serial.println("Failed to start access point");
    while (true) {
      delay(1000);
    }
  }

  Serial.println();
  Serial.print("Access point started: ");
  Serial.println(AP_SSID);
  Serial.print("Open http://");
  Serial.println(WiFi.softAPIP());  // default is 192.168.4.1

  server.on("/", handleRoot);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}