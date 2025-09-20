#include <Adafruit_NeoPixel.h>

class Effect
{
public:
  Effect(int pixelsTotal, Adafruit_NeoPixel &strip);
  virtual void step();
  virtual void mode();

protected:
  uint32_t* pixels;
  int length;
  Adafruit_NeoPixel &strip;
  void apply();
};