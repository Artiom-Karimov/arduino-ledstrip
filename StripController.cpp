#include "StripController.h"

StripController::StripController(Adafruit_NeoPixel &neopixel) : strip(neopixel)
{
  length = strip.numPixels();
  state = new uint32_t[length];
  for (int i = 0; i < length; i++)
  {
    state[i] = 0;
  }
}

StripController::~StripController() {
  delete[] state;
}

uint16_t StripController::getLength()
{
  return length;
}

void StripController::set(uint16_t index, uint32_t color)
{
  uint8_t red = color >> 16;
  uint8_t green = color >> 8;
  uint8_t blue = color;

  set(index, red, green, blue);
}

void StripController::set(uint16_t index, uint8_t red, uint8_t green, uint8_t blue)
{
  if (index >= length)
    return;

  state[index] = ((uint32_t)red << 16) | ((uint32_t)green << 8) | blue;

  green = (green * GREEN_CORRECTION) / 100;
  blue = (blue * BLUE_CORRECTION) / 100;

  strip.setPixelColor(index, strip.Color(red, green, blue));
}

void StripController::show()
{
  strip.show();
}

uint32_t StripController::get(uint16_t index)
{
  if (index >= length)
    return 0;

  return state[index];
}