

class SDcard
{
private:
  int data_pin_ = 0;
  bool is_active_ = false;

public:
  SDcard(int pin) { if (pin > 0 && pin < 32) {data_pin_ = pin;} }

  bool begin()
  {
    for (int i = 0; i < 5; i++)
    {
      is_active_ = SD.begin(data_pin_);
    }

    return is_active_;
  }

  int data_pin() { return data_pin_; }
  
  bool is_active() { return is_active_; }

  String contents()
  {
    if (!is_active_) { return "SD NOT CONNECTED"; }

    String result = "";
    listDir(result);

    return result;
  }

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


};