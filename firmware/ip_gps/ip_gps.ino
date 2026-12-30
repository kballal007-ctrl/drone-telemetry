#include <Arduino.h>
#include <TinyGPSPlus.h>
#include <Wire.h>
#include <Adafruit_BME280.h>

int RXPin = 16;
int TXPin = 17;
TinyGPSPlus gps;
HardwareSerial gpsSerial(1);
Adafruit_BME280 bme;

void setup() {
  Serial.begin(115200);
 gpsSerial.begin(9600, SERIAL_8N1, 16, 17);
  delay(10);

Wire.begin (21,22);
if (!bme.begin (0x76))
{
  Serial.println("BME280 not found");
}

Wire.beginTransmission(0x68);
Wire.write(0x6B);
Wire.write(0);
Wire.endTransmission();
}
void loop() {

while (gpsSerial.available() > 0)
    (gps.encode(gpsSerial.read()));
  if (gps.location.isValid()) {
    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);
    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);
    Serial.print("Altitude: ");
    Serial.println(gps.altitude.meters());
  } else {
    Serial.println("Location: Not Available");
  }

  Serial.print("Date: ");
  if (gps.date.isValid()) {
    Serial.print(gps.date.month());
    Serial.print("/");
    Serial.print(gps.date.day());
    Serial.print("/");
    Serial.println(gps.date.year());
  } else {
    Serial.println("Not Available");
  }

  Serial.print("Time: ");
  if (gps.time.isValid()) {
    if (gps.time.hour() < 10) Serial.print(F("0"));
    Serial.print(gps.time.hour());
    Serial.print(":");
    if (gps.time.minute() < 10) Serial.print(F("0"));
    Serial.print(gps.time.minute());
    Serial.print(":");
    if (gps.time.second() < 10) Serial.print(F("0"));
    Serial.print(gps.time.second());
    Serial.print(".");
    if (gps.time.centisecond() < 10) Serial.print(F("0"));
    Serial.println(gps.time.centisecond());
  } else {
    Serial.println("Not Available");
  }

  Serial.print("Pressure: ");
  Serial.println(bme.readPressure()/100);
  Serial.print("Temperature: ");
  Serial.println(bme.readTemperature());
  Serial.print("Humidity: ");
  Serial.println(bme.readHumidity());

  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 6);
  int16_t ax = Wire.read() << 8 | Wire.read();
  int16_t ay = Wire.read() << 8 | Wire.read();
  int16_t az = Wire.read() << 8 | Wire.read();
  
  Serial.print("AccelX: ");
  Serial.println(ax / 16384.0 * 9.81);
  Serial.print("AccelY: ");
  Serial.println(ay / 16384.0 * 9.81);
  Serial.print("AccelZ: ");
  Serial.println(az / 16384.0 * 9.81);



  Serial.println();
  Serial.println();
  delay(1000);
}
