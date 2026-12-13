
// ADXL345 class is used to control the adxl345 accelerometer.
class ADXL345
{
private:
  // An object for the sensor.
  Adafruit_ADXL345_Unified adxl = Adafruit_ADXL345_Unified(12345);

  // A flag indicating whether the sensor has been initialized successfully.
  bool is_active_ = false;

public:

  // A function used to initialize the sensor. Returns true if the initialization succeeds and false otherwise.
  bool begin()
  {
    // Attempts to initialize the sensor for five times in case of random failures.
    for (int i = 0; i < 5; i++)
    {
      is_active_ = adxl.begin();
    }

    // If the sensor was initialized sets some parameters.
    if (is_active_);
    {
      adxl.setRange(ADXL345_RANGE_16_G);
      adxl.setDataRate(ADXL345_DATARATE_3200_HZ);
    }

    return is_active_;
  }

  // Getter functions
  bool is_active() { return is_active_; }
  // Total acceleration is calculated using the xyz components.
  float acceleration()
  {
    sensors_event_t event;
    adxl.getEvent(&event);

    return sqrt(event.acceleration.x*event.acceleration.x + event.acceleration.y*event.acceleration.y + event.acceleration.z*event.acceleration.z);
  }

};
