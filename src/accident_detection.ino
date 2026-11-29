/*
  Tilt Detection - IoT-Based Accident Alert System
  Hardware: ESP8266 NodeMCU + MPU6050
  IDE: Arduino IDE

  IMPORTANT:
  Replace the placeholder Wi-Fi credentials, API key, and mobile number
  before testing. Do NOT publish real credentials in a public repository.

  This sketch uses accelerometer tilt for possible accident detection.
  Accelerometer-based speed estimation is experimental and can drift;
  it is not a reliable substitute for GPS or wheel-speed sensing.
*/

#include <Wire.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <math.h>

const uint8_t MPU = 0x68;  // MPU6050 I2C address (AD0 low)

// Wi-Fi credentials (placeholders)
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// CircuitDigest SMS API details (placeholders)
const char* apiKey = "YOUR_CIRCUITDIGEST_API_KEY";
const char* templateID = "YOUR_TEMPLATE_ID";
const char* mobileNumber = "91XXXXXXXXXX";  // country code + number

// Raw MPU6050 readings
int16_t AcX, AcY, AcZ, GyX, GyY, GyZ;
float ax, ay, az;

// Experimental speed estimate (m/s)
float speed = 0.0;
unsigned long lastTime = 0;

// Detection thresholds
const float SPEED_LIMIT = 12.0;       // 12 m/s = 43.2 km/h
const float ACCIDENT_ANGLE = 80.0;    // degrees

// SMS message variables
String var1, var2;

void setup() {
  Serial.begin(9600);

  // I2C: SDA = D2, SCL = D1 on NodeMCU ESP8266
  Wire.begin(D2, D1);
  delay(2000);

  // Wake up MPU6050 (PWR_MGMT_1 register 0x6B)
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  // Check sensor connection
  Wire.beginTransmission(MPU);
  if (Wire.endTransmission() != 0) {
    Serial.println("MPU6050 not found! Check wiring.");
    while (true) {
      delay(1000);
    }
  }
  Serial.println("MPU6050 initialized.");

  // Connect to Wi-Fi (wait until connected)
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  lastTime = millis();
}

void loop() {
  static int warmup = 0;

  // Ignore the first few readings after startup
  if (warmup < 10) {
    warmup++;
    delay(100);
    return;
  }

  readMPU();

  // Convert accelerometer raw readings to g (default +/-2g range)
  ax = AcX / 16384.0;
  ay = AcY / 16384.0;
  az = AcZ / 16384.0;

  // Calculate elapsed time in seconds
  unsigned long currentTime = millis();
  float dt = (currentTime - lastTime) / 1000.0;
  lastTime = currentTime;

  // Experimental speed estimation from acceleration magnitude
  float accel_mag = sqrt(ax * ax + ay * ay + az * az) - 1.0; // approximate gravity removal
  if (fabs(accel_mag) < 0.05) {
    accel_mag = 0.0;  // simple noise filter
  }

  speed += accel_mag * 9.81 * dt;
  if (speed < 0.0) {
    speed = 0.0;
  }

  // Overspeed alert (experimental speed estimate)
  if (speed > SPEED_LIMIT) {
    Serial.print("Overspeed condition! Estimated speed: ");
    Serial.print(speed * 3.6, 1);
    Serial.println(" km/h");

    var1 = "Overspeed Alert!";
    var2 = String(speed * 3.6, 1) + " km/h";
    sendSMS();
    delay(5000);  // simple cooldown to reduce repeated SMS alerts
  }

  // Tilt-based possible accident detection
  float angle = atan2(sqrt(ax * ax + ay * ay), az) * 180.0 / PI;
  if (angle > ACCIDENT_ANGLE) {
    Serial.print("Possible accident detected! Tilt angle: ");
    Serial.print(angle, 1);
    Serial.println(" degrees");

    var1 = "Accident Detected!!";
    var2 = "Tilt: " + String(angle, 1) + " deg";
    sendSMS();
    delay(5000);  // simple cooldown to reduce repeated SMS alerts
  }

  delay(100);
}

// Read 14 bytes from MPU6050 starting at accelerometer X register (0x3B)
void readMPU() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU, (uint8_t)14, (uint8_t)true);

  if (Wire.available() < 14) {
    Serial.println("MPU6050 read error: insufficient data.");
    return;
  }

  AcX = (Wire.read() << 8) | Wire.read();
  AcY = (Wire.read() << 8) | Wire.read();
  AcZ = (Wire.read() << 8) | Wire.read();

  // The next 2 bytes are temperature; read and discard them.
  int16_t Temp = (Wire.read() << 8) | Wire.read();
  (void)Temp;

  GyX = (Wire.read() << 8) | Wire.read();
  GyY = (Wire.read() << 8) | Wire.read();
  GyZ = (Wire.read() << 8) | Wire.read();
}

// Send SMS through CircuitDigest API
void sendSMS() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("SMS not sent: Wi-Fi is disconnected.");
    return;
  }

  WiFiClientSecure client;
  // NOTE: setInsecure() skips TLS certificate validation.
  // For production, configure certificate validation instead.
  client.setInsecure();

  HTTPClient http;
  String apiUrl = String("https://www.circuitdigest.cloud/send_sms?ID=") + templateID;

  if (!http.begin(client, apiUrl)) {
    Serial.println("Could not start HTTPS request.");
    return;
  }

  http.addHeader("Authorization", apiKey);
  http.addHeader("Content-Type", "application/json");

  String payload = String("{\"mobiles\":\"") + mobileNumber +
                   "\",\"var1\":\"" + var1 +
                   "\",\"var2\":\"" + var2 + "\"}";

  int code = http.POST(payload);

  if (code == 200) {
    Serial.println("SMS request successful!");
    Serial.println(http.getString());
  } else {
    Serial.print("SMS request failed. HTTP code: ");
    Serial.println(code);
    Serial.println(http.getString());
  }

  http.end();
}
