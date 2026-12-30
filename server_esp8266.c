#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "ESP01-Server";
const char* password = "password123";

ESP8266WebServer server(80);

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);   // GPIO2 on bare ESP-01 (use D1/5 on NodeMCU)
  digitalWrite(2, LOW); // Start OFF

  // Create Wi-Fi Hotspot (Default Server IP: 192.168.4.1)
  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  // Endpoint 1: Turn LED ON
  server.on("/on", []() {
    digitalWrite(2, HIGH);
    server.send(200, "text/plain", "ESP8266: LED turned ON");
  });

  // Endpoint 2: Turn LED OFF
  server.on("/off", []() {
    digitalWrite(2, LOW);
    server.send(200, "text/plain", "ESP8266: LED turned OFF");
  });

  // Endpoint 3: Send status/data back to ESP32
  server.on("/status", []() {
    String state = digitalRead(2) ? "ON" : "OFF";
    server.send(200, "text/plain", "Current LED state: " + state);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}
