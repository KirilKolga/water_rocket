
// DataLogger class is used to control data logging to the SD card.
class DataLogger
{
private:
  // A flag indicating whether the logging session is running.
  bool is_logging_ = false;

  // Stores the time when logging starts.
  unsigned long log_start_time_;

  // Handles to which the files inside the dataLog directory are assigned when logging starts.
  File acceleration_log;
  File pressure_log;
  File altitude_log;

  // Databuffers that temporarily hold log data before its written on the SD card.
  // Indices indicating where to write the next data in each buffer.
  char acceleration_buffer[2048];
  int acceleration_index;

  char pressure_buffer[2048];
  int pressure_index;

  char altitude_buffer[2048];
  int altitude_index;

public:

  // A function to start a new logging session.
  // Creates new dataLog directory, assignes the file handles, and updates the indicies and flags.
  bool startLog(SDcard& sd)
  {
    if (is_logging_ || !sd.isActive()) return false;

    String path = "/dataLog" + String(sd.nextDataLogIndex());

    if (!sd.createDataLogFolder()) return false;

    acceleration_log = SD.open(path + "/acceleration.csv", FILE_APPEND);
    pressure_log = SD.open(path + "/pressure.csv", FILE_APPEND);
    altitude_log = SD.open(path + "/altitude.csv", FILE_APPEND);

    if (!acceleration_log || !pressure_log || !altitude_log)
    {
      acceleration_log.close();
      pressure_log.close();
      altitude_log.close();

      return false;
    }

    acceleration_index = 0;
    pressure_index = 0;
    altitude_index = 0;

    log_start_time_ = micros();

    is_logging_ = true;
    return true;
  }

  // A function to stop the logging session.
  // Closes the log files and updates flags.
  bool stopLog()
  {
    if (!is_logging_) return false;

    acceleration_log.close();
    pressure_log.close();
    altitude_log.close();

    is_logging_ = false;

    return true;
  }

  // A function to log the data.
  // Writes the data to the buffers and flushes it to the SD card when they are full.
  void log(float acceleration, float pressure, float altitude, unsigned long now)
  {
    unsigned long time = now - log_start_time_;

    acceleration_index += snprintf(acceleration_buffer + acceleration_index, sizeof(acceleration_buffer) - acceleration_index, "%lu,%.2f\n", time, acceleration);
    pressure_index += snprintf(pressure_buffer + pressure_index, sizeof(pressure_buffer) - pressure_index, "%lu,%.2f\n", time, pressure);
    altitude_index += snprintf(altitude_buffer + altitude_index, sizeof(altitude_buffer) - altitude_index, "%lu,%.2f\n", time, altitude);

    if (acceleration_index > sizeof(acceleration_buffer) - 200)
    {
      acceleration_log.write((const uint8_t*)acceleration_buffer, acceleration_index);
      acceleration_log.flush();
      acceleration_index = 0;
    }

    if (pressure_index > sizeof(pressure_buffer) - 200)
    {
      pressure_log.write((const uint8_t*)pressure_buffer, pressure_index);
      pressure_log.flush();
      pressure_index = 0;
    }

    if (altitude_index > sizeof(altitude_buffer) - 200)
    {
      altitude_log.write((const uint8_t*)altitude_buffer, altitude_index);
      altitude_log.flush();
      altitude_index = 0;
    }
  }

  // Getter function
  bool isLogging() { return is_logging_; }

};