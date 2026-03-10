#include <WiFi.h>
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const int SENSOR_PIN_TR16=5;
const int SENSOR_PIN_ECHO=18;
void setup() {
  // put your setup code here, to run once:
Serial.begin(115200);
  delay(500);
  Serial.println("\nSmart Waste Monitoring - ESP32");
  pinMode(SENSOR_PIN_TRIG, OUTPUT);
  pinMode(SENSOR_PIN_ECHO, INPUT);
  digitalWrite(SENSOR_PIN_TRIG, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:

unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {
    if (now - lastRead >= WIFI_RETRY_MS) {
      lastRead = now;
      wifiConnect();
    }
    delay(100);
    return;
  }

  if (now - lastRead >= INTERVAL_READ_MS) {
    lastRead = now;
    float distCm = ultrasonicReadCm();
    lastFillLevel = distanceToFillLevel(distCm);
    Serial.printf("[Sensor] %.1f cm -> %d%%\n", distCm, lastFillLevel);
    lastStatus = fillLevelToStatus(lastFillLevel);
  }

  if (now - lastSend >= INTERVAL_SEND_MS) {
    lastSend = now;
    if (sendReadingToServer(lastFillLevel, lastStatus))
      Serial.printf("[OK] fill=%d %% %s\n", lastFillLevel, lastStatus);
    else
      Serial.println("[WARN] Send failed");
  }

  delay(100);
}

