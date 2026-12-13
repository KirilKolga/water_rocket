
// State class is used to hold the rocket's current state and control the sensors, SD card and the datalogger.
class State
{
private:
  // A flag indicating whether all components had been initialized successfully.
  bool is_active_ = false;

  // Handles for the sensors, SD card, and datalogger.
  BMP280& bmp;
  ADXL345& adxl;
  SDcard& sd;
  DataLogger& logger;

  // Variables that hold last measured acceleration, pressure, and altitude values.
  float pressure_;
  float altitude_;
  float acceleration_;

public:

  // The constructor takes the sensor, SD card, and datalogger objects as parameters.
  State(BMP280& barometer, ADXL345& accelerometer, SDcard& sd_card, DataLogger& log) : bmp(barometer), adxl(accelerometer), sd(sd_card), logger(log) {}

  // Initializes all components. Returns true if the initialization succeeds and false otherwise.
  bool begin()
  {
    if (bmp.begin() && adxl.begin() && sd.begin()) { is_active_ = true; }

    return is_active_;
  }

  // Called from the main loop to update the stored sensor readings.
  void update()
  {
    if (!is_active_) return;

    pressure_ = bmp.pressure();
    altitude_ = bmp.altitude();
    acceleration_ = adxl.acceleration();
  }

  // Starts a new logging session. Returns true if logging started successfully, and flase otherwise.
  bool startLogging()
  {
    return logger.startLog(sd);
  }

  // Uses the logger to log stored sensor readings.
  void logData(unsigned long now)
  {
    logger.log(acceleration_, pressure_, altitude_, now);
  }

  // Calls SD's wipe function.
  bool SDwipe() { return sd.wipe(); }

  // Returns contents of the SD card in a string.
  String SDcontents() { return sd.contents(); }

  // Getter functions.
  float acceleration() { return acceleration_; }
  float pressure() { return pressure_; }
  float altitude() { return altitude_; }
  bool isLogging() { return logger.isLogging(); }


  
};
