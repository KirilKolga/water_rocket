

class BMP280
{
private:
  Adafruit_BMP280 bmp;
  bool is_active_ = false;

public:
  
  bool begin() 
  {
    for (int i = 0; i < 5; i++)
    {
      is_active_ = bmp.begin(0x76);
    }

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

  bool is_active() { return is_active_; }

  float pressure() { return bmp.readPressure(); }
  float altitude() { return bmp.readAltitude(); }

};