
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

// Sensor pins
#define LIGHT_SENSOR 34
#define MIC_SENSOR 35

// MicroSD pins
#define SD_CS 5
#define SD_SCK 18
#define SD_MISO 19
#define SD_MOSI 23

const unsigned long INTERVAL = 2000;
unsigned long previousMillis = 0;

bool sdReady = false;

void setup() {
  Serial.begin(115200);
  delay(500);

  analogReadResolution(12);

  pinMode(LIGHT_SENSOR, INPUT);
  pinMode(MIC_SENSOR, INPUT);

  Serial.println("ESP32 IoT Monitoring System");
  Serial.println("---------------------------");

  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  if (SD.begin(SD_CS, SPI)) {
    sdReady = true;
    Serial.println("MicroSD Card Connected");

    if (!SD.exists("/sensor_log.csv")) {
      File file = SD.open("/sensor_log.csv", FILE_WRITE);
      if (file) {
        file.println("Uptime,Light,Microphone");
        file.close();
      }
    }
  } else {
    Serial.println("MicroSD Card Not Detected");
  }

  Serial.println("System Ready");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= INTERVAL) {
    previousMillis = currentMillis;

    int lightValue = analogRead(LIGHT_SENSOR);
    int micValue = analogRead(MIC_SENSOR);

    Serial.print("Light: ");
    Serial.print(lightValue);

    Serial.print(" | Microphone: ");
    Serial.println(micValue);

    if (sdReady) {
      File file = SD.open("/sensor_log.csv", FILE_APPEND);

      if (file) {
        file.print(currentMillis);
        file.print(",");
        file.print(lightValue);
        file.print(",");
        file.println(micValue);
        file.close();
      } else {
        Serial.println("SD Write Error");
      }
    }
  }
}
