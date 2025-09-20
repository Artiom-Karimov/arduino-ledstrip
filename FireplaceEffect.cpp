#include "FireplaceEffect.h"

FireplaceEffect::FireplaceEffect(int pixelsTotal, Adafruit_NeoPixel &strip) : Effect(pixelsTotal, strip)
{
}

void FireplaceEffect::step()
{
  for (int i = 0; i < length; i++)
  {
    pixels[i] = getNewColor(i);
  }
  apply();
}

void FireplaceEffect::mode()
{
}

uint32_t FireplaceEffect::getNewColor(uint16_t index)
{
  return randomizeColor(pixels[index]);
}

uint32_t FireplaceEffect::randomizeColor(uint32_t currentColor)
{
  uint8_t red = currentColor >> 16;
  uint8_t green = currentColor >> 8;

  red = randomize(red, RedMin, RedMax);
  green = randomize(green, GreenMin, GreenMax);

  return strip.Color(red, green, 0);
}

uint8_t FireplaceEffect::randomize(uint8_t input, uint8_t lowerBound, uint8_t upperBound)
{
  int alterValue = random(-10, 11);
  input += alterValue;
  if (input < lowerBound || input > upperBound)
    input -= alterValue * 2;
  return input;
}