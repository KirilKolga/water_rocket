#include <cmath>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <Adafruit_BMP280.h>
#include <SD.h>
#include <string>

#include "BMP280.h"
#include "ADXL345.h"
#include "SDCard.h"
#include "State.h"

constexpr int update_frequency = 1; // Hz

constexpr unsigned long update_interval_us = 1000000 / update_frequency;
unsigned long last_update_us = 0;


BMP280 bmp;
ADXL345 adxl;
SDcard sd(10);

State rocket1(bmp, adxl, sd);

void setup() 
{
  Wire.begin(5, 6);
  SPI.begin(4, 3, 7, 10);
  Serial.begin(115200);
  delay(2000);

  rocket1.begin();
  Serial.println(rocket1.SDwipe());
  Serial.println(rocket1.SDcontents());


}

void loop()
{
  unsigned long now = micros();

  if (now - last_update_us >= update_interval_us)
  {
    last_update_us = now;
    rocket1.update();
    Serial.print(rocket1.acceleration());
    Serial.print(", ");
    Serial.println(rocket1.altitude());
  }
}
