

class State
{
private:
  unsigned long start_time_;
  bool is_active_ = false;

  BMP280& bmp;
  ADXL345& adxl;
  SDcard& sd;

  float pressure_;
  float altitude_;
  float acceleration_;

public:
  State(BMP280& barometer, ADXL345& accelerometer, SDcard& sd_card) : bmp(barometer), adxl(accelerometer), sd(sd_card) {}

  bool begin()
  {
    if (bmp.begin() && adxl.begin() && sd.begin())
    {
      is_active_ = true;
      start_time_ = millis();
    }

    return is_active_;
  }

  void update()
  {
    if (!is_active_) return;

    pressure_ = bmp.pressure();
    altitude_ = bmp.altitude();
    acceleration_ = adxl.acceleration();
  }

  float acceleration() { return acceleration_; }
  float altitude() { return altitude_; }

  String SDcontents() { return sd.contents(); }
  bool SDwipe() { return sd.wipe(); }

  
};
