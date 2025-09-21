#ifndef ADAFRUIT_NEO_PIXEL_H
#define ADAFRUIT_NEO_PIXEL_H
#include <Adafruit_NeoPixel.h>
#endif

#define GREEN_CORRECTION 40
#define BLUE_CORRECTION 40

class StripController {
  public:
    StripController(Adafruit_NeoPixel &neopixel);
    ~StripController();
    uint16_t getLength();
    void set(uint16_t index, uint32_t color);
    void set(uint16_t index, uint8_t red, uint8_t green, uint8_t blue);
    uint32_t get(uint16_t index);
    void show();

  protected:
    Adafruit_NeoPixel strip;
    uint16_t length;
    uint32_t **state;
};