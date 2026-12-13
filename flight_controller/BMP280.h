
// BMP280 class is used to control the bmp280 barometer.
class BMP280
{
private:
  // An object for the sensor.
  Adafruit_BMP280 bmp;

  // A flag indicating whether the sensor has been initialized successfully.
  bool is_active_ = false;

public:
  
  // A function used to initialize the sensor. Returns true if the initialization succeeds and false otherwise.
  bool begin() 
  {
    // Attempts to initialize the sensor for five times in case of random failures.
    for (int i = 0; i < 5; i++)
    {
      is_active_ = bmp.begin(0x76);
    }

    // If the sensor was initialized sets some parameters.
    if (is_active_);
    {
      bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     /* Operating Mode. */
                 Adafruit_BMP280::SAMPLING_X2,    /* Temp. oversampling */
                 Adafruit_BMP280::SAMPLING_X16,   /* Pressure oversampling */
                 Adafruit_BMP280::FILTER_X16,     /* Filtering. */
                 Adafruit_BMP280::STANDBY_MS_500); /* Standby time. */
    }

    return is_active_;
  }

  // Getter functions
  bool isActive() { return is_active_; }
  float pressure() { return bmp.readPressure(); }
  float altitude() { return bmp.readAltitude(); }

};