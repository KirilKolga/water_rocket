
class ADXL345
{
private:
  Adafruit_ADXL345_Unified adxl = Adafruit_ADXL345_Unified(12345);
  bool is_active_ = false;

public:

  bool begin()
  {
    for (int i = 0; i < 5; i++)
    {
      is_active_ = adxl.begin();
    }

    if (is_active_);
    {
      adxl.setRange(ADXL345_RANGE_16_G); // Set the G range to maximum (16 G)
      adxl.setDataRate(ADXL345_DATARATE_3200_HZ); // Set the datarate to maximum (3200 Hz)
    }

    return is_active_;
  }

  bool is_active() { return is_active_; }

  float acceleration()
  {
    sensors_event_t event;
    adxl.getEvent(&event);

    return sqrt(event.acceleration.x*event.acceleration.x + event.acceleration.y*event.acceleration.y + event.acceleration.z*event.acceleration.z);
  }

};
