#include <ESP8266WiFi.h>

// Replace these with your own Wi-Fi credentials when testing locally.
// Keep real credentials out of your public GitHub repository.
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

void setup() {
  Serial.begin(9600);
  delay(100);

  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(ssid);

  int timeout = 0;
  const int maxAttempts = 20; // 20 seconds maximum

  while (WiFi.status() != WL_CONNECTED && timeout < maxAttempts) {
    delay(1000);
    Serial.print(".");
    timeout++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi connected successfully!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to Wi-Fi.");
    Serial.println("Check the network name and password, then reset the ESP8266.");
  }
}

void loop() {
  // This test only checks Wi-Fi connectivity.
  // No sensor reading or accident detection is performed.
}
