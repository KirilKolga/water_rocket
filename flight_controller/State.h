

class State
{
private:
  unsigned long passed_time_;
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
    is_active_ = (bmp.begin() && adxl.begin() && sd.begin());

    return is_active_;
  }

  void update()
  {
    pressure_ = bmp.pressure();
    altitude_ = bmp.altitude();
    acceleration_ = adxl.acceleration();
  }

  float acceleration() { return acceleration_; }

  
};
