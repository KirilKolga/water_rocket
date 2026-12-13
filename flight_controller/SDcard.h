
// SDcard class is used to control the SD card adapter.
class SDcard
{
private:
  // Data pin variable tells to which pin the CS wire is connected.
  int data_pin_ = 0;
  // A flag indicating whether the SD adapter has been initialized successfully.
  bool is_active_ = false;

  // A private helper function that formats the SD card's contents into the provided string.
  // Modifies the string directly and returns nothing.
  void listDir(String &output, const char* dirname = "/", uint8_t levels = 4, String indent = "") // Default directory is "/", default depth level is 4, String indent helps to print the results
  {
    File root = SD.open(dirname); // Open the directory or folder
    if (!root || !root.isDirectory()) return; // Check if it crash and is it actually directory/folder

    File file = root.openNextFile(); // Open the first file in root directory

    while (file) // Continue, while there is more files in the directory
    {
      if (file.isDirectory()) // Check if the file is itself a directory
      { // If so, print its name
        output += indent;
        output += "[DIR] ";
        output += (String(file.name()) + "\n");

        // Check how deep user wanted to go in directories

        if (levels) 
        { // Start recursion by opening the directory through that function
          String path = String(dirname);
          if (path != "/") path += "/";
          path += file.name();

          listDir(output, path.c_str(), levels - 1, indent + "  "); // Take one level off and make indent longer
        }

      } 
      else // If the file isn't a directory print it out
      {
        output += indent;
        output += "FILE: ";
        output += file.name();
        output += " (";
        output += String(file.size());
        output += " bytes)\n";
      }

      file = root.openNextFile(); // Go to the next file
    }
  }

public:
  // The constructor takes the CS data pin as a parameter.
  SDcard(int pin) { if (pin > 0 && pin < 32) {data_pin_ = pin;} }

  // A function used to initialize the SD adapter. Returns true if the initialization succeeds and false otherwise.
  bool begin()
  {
    // Attempts to initialize the adapter for five times in case of random failures.
    for (int i = 0; i < 5; i++)
    {
      is_active_ = SD.begin(data_pin_);
    }

    return is_active_;
  }

  // A function used to create a string description of the SD card's contents.
  // Internally uses a private listDir function to actually format the contents.
  String contents()
  {
    if (!is_active_) { return "SD NOT CONNECTED"; }

    // The string variable to which the contents will be written.
    String result = "";

    listDir(result);

    return result;
  }

  // A function used to delete all contents on the SD card.
  // Can also be called to delete a specific directory by passing its path as the dirname parameter.
  bool wipe(fs::FS &fs = SD, const char * dirname = "/", uint8_t levels = 10) 
  {
    File root = fs.open(dirname);

    if (!root || !root.isDirectory()) { return false; }

    File file = root.openNextFile();
    while (file) {
        String fileName = file.name();
        String fullPath = String(dirname) + "/" + fileName;
        
        // Handle Directories
        if (file.isDirectory()) {
            if (levels) {
                // Recursive call to empty the folder first
                wipe(fs, fullPath.c_str(), levels - 1);
            }
            // Remove the now-empty directory
            fs.rmdir(fullPath.c_str());
        } 
        // Handle Files
        else {
            fs.remove(fullPath.c_str());
        }
        file = root.openNextFile();
    }

    return true;
  }

  // Generates an index for the next dataLog directory.
  // Determines the index by scanning the names of existing dataLog directories.
  int nextDataLogIndex()
  {
    // Go through existing dataLog folders to find the largest index already used
    int maxIndex = 0; // Store the largest index

    File root = SD.open("/"); // Open a root directory (in which are all dataLog folders)

    File entry = root.openNextFile(); // Open first file ine the root

    while(entry) // Check all the files until there is nothing left
    {
      if (entry.isDirectory()) // Check if the file is a directory
      {
        String name = entry.name();
        if (name.startsWith("dataLog")) // Check if its name starts with "dataLog"
        {
          int index = name.substring(7).toInt(); // Store its index

          if (index > maxIndex) // Compare the index to the largest
          {
            maxIndex = index; // Switch the largest index
          }
        }
      }
      entry = root.openNextFile(); // Go to the next file
    }

    return maxIndex + 1; // Return the next index
  }

  // Creates new dataLog directory.
  // Every dataLog directory contains three CSV files for acceleration, pressure, and altitude values.
  bool createDataLogFolder()
  {
    String path = "/dataLog" + String(nextDataLogIndex());

    if (SD.mkdir(path))
    {
      File acceleration = SD.open(path + "/acceleration.csv", FILE_WRITE);
      File pressure = SD.open(path + "/pressure.csv", FILE_WRITE);
      File altitude = SD.open(path + "/altitude.csv", FILE_WRITE);

      if (acceleration && pressure && altitude)
      {
        acceleration.println("time,acceleration");
        acceleration.close();

        pressure.println("time,pressure");
        pressure.close();

        altitude.println("time,altitude");
        altitude.close();

        return true;
      }
    }

    return false;
  }

  // Getter functions.
  int dataPin() { return data_pin_; }
  bool isActive() { return is_active_; }


};