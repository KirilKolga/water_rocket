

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

};