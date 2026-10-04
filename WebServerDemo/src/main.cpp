// LED control webserver demo
// from https://www.oceanlabz.in/getting-started-with-esp32-wi-fi/#What_is_Access_Point_Mode

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Access Point credentials
const char* ssid = "ESP32_Hotspot";
const char* password = "12345678";

// Create web server on port 80
WebServer server(80);

// Define LED pin (GPIO 2 for onboard LED)
const int ledPin = 2;
bool ledState = LOW;

// HTML content to be served
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 LED Control</title>
  <style>
    body { font-family: Arial; text-align: center; margin-top: 50px; }
    .button {
      padding: 16px 36px; margin: 20px; font-size: 20px;
      border: none; border-radius: 10px; cursor: pointer;
    }
    .on { background-color: #4CAF50; color: white; }
    .on:hover { background-color: #45a049; }
    .off { background-color: #f44336; color: white; }
    .off:hover { background-color: #da190b; }
  </style>
</head>
<body>
  <h1>ESP32 LED Control</h1>
  <p><strong>Status:</strong> <span id="ledStatus">%STATE%</span></p>
  <button class="button on" onclick="location.href='/led/on'">Turn ON</button>
  <button class="button off" onclick="location.href='/led/off'">Turn OFF</button>
</body>
</html>
)rawliteral";

void handleRoot() {
  String html = htmlPage;
  html.replace("%STATE%", ledState ? "ON" : "OFF");
  server.send(200, "text/html", html);
}

void handleLedOn() {
  digitalWrite(ledPin, HIGH);
  ledState = true;
  handleRoot();
}

void handleLedOff() {
  digitalWrite(ledPin, LOW);
  ledState = false;
  handleRoot();
}

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState);

  // Start Access Point
  WiFi.softAP(ssid, password);
  Serial.println("Access Point Started");
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());

  // Define routes
  server.on("/", handleRoot);
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);
  server.begin();
}

void loop() {
  server.handleClient();
}