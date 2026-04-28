#include <MPU6050_tockn.h>
#include <SD.h>
#include <SPI.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>
#include <Wire.h>

SoftwareSerial ss(4, 3);
TinyGPSPlus gps;
MPU6050 mpu6050(Wire);

const int chipSelect = 10;
const int statusLed = 5; // Pin for your external LED

void setup() {
  pinMode(statusLed, OUTPUT);
  Serial.begin(9600);
  ss.begin(9600);
  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);

  if (!SD.begin(chipSelect)) {
    while (1)
      ;
  }
}

void loop() {
  while (ss.available() > 0) {
    if (gps.encode(ss.read())) {
      // LED Logic
      if (gps.satellites.value() > 3) {
        digitalWrite(statusLed, HIGH); // Solid light = Good Fix
        logData();
        delay(1000);
      } else {
        // Simple blink while searching
        digitalWrite(statusLed, !digitalRead(statusLed));
        delay(500);
      }
    }
  }
}

void logData() {
  mpu6050.update();
  File dataFile = SD.open("gps_log.csv", FILE_WRITE);
  if (dataFile) {
    char timestamp[25];
    sprintf(timestamp, "%02d/%02d/%02d,%02d:%02d:%02d", gps.date.month(),
            gps.date.day(), gps.date.year(), gps.time.hour(), gps.time.minute(),
            gps.time.second());
    dataFile.print(timestamp);
    dataFile.print(",");
    dataFile.print(gps.location.lat(), 6);
    dataFile.print(",");
    dataFile.print(gps.location.lng(), 6);
    dataFile.print(",");
    dataFile.print(gps.speed.kmph());
    dataFile.print(",");
    dataFile.print(mpu6050.getAccX());
    dataFile.print(",");
    dataFile.print(mpu6050.getAccY());
    dataFile.print(",");
    dataFile.println(mpu6050.getAccZ());
    dataFile.close();
  }
}
