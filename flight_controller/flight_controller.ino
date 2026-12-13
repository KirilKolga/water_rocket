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
#include "Data_logger.h"
#include "State.h"

// Update frequency sets the rate at which the sensors are updated and the data logged.
constexpr int update_frequency = 50; // Hz
constexpr unsigned long update_interval_us = 1000000 / update_frequency;

// Last update stores the time when the last update/log was done in microseconds.
unsigned long last_update_us = 0;


BMP280 bmp;
ADXL345 adxl;
SDcard sd(10);
DataLogger logger;

State rocket1(bmp, adxl, sd, logger);

void setup() 
{
  Wire.begin(5, 6);
  SPI.begin(4, 3, 7, 10);
  Serial.begin(115200);
  delay(2000);
  

  Serial.println(rocket1.begin());

  //rocket1.SDwipe();

  Serial.println(rocket1.SDcontents());
  
  //Serial.println(rocket1.startLogging());



}

void loop()
{
  // Update the time passed since initialization.
  unsigned long now = micros();

  // The if statement is used to check whether the state should be updated. That is, whether enough time has passed since the last update.
  if (now - last_update_us >= update_interval_us)
  {
    last_update_us = now;

    rocket1.update();

    // Sensor data is logged to the SD card if the logging has started.
    if (rocket1.isLogging())
    {
      rocket1.logData(now);
    }
  }
}
