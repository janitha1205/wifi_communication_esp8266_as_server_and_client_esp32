#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "ESP01-Server";
const char* password = "password123";
const String serverBaseUrl = "http://192.168.4.1";

void sendRequest(String endpoint) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverBaseUrl + endpoint);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.println("Server Reply: " + http.getString());
    } else {
      Serial.println("HTTP Request Failed");
    }
    http.end();
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to ESP8266 Server");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to ESP8266!");
}

void loop() {
  sendRequest("/on");      // Tell ESP8266 to turn LED ON
  sendRequest("/status");  // Ask ESP8266 for confirmation
  delay(1000);

  sendRequest("/off");     // Tell ESP8266 to turn LED OFF
  sendRequest("/status");  // Ask ESP8266 for confirmation
  delay(1000);
}
