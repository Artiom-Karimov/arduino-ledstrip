#include <Arduino.h>

class PullupButton {
  public:
    PullupButton(int pin, void (*callback)(void));
    void setup();
    void read();

  protected:
    void (*callback)(void);
    int pin;
    bool previousState;
};