#include <cmath>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <Adafruit_BMP280.h>
#include <SD.h>

#include "BMP280.h"
#include "ADXL345.h"
#include "SDCard.h"
#include "State.h"


BMP280 bmp;
ADXL345 adxl;
SDcard sd(4);

State rocket1(bmp, adxl, sd);

void setup() 
{
  Serial.begin(115200);
  delay(2000);

  Serial.println(rocket1.begin());

}

void loop()
{
  rocket1.update();
  //Serial.println(rocket1.acceleration());
}
