#include "FireplaceEffect.h"

FireplaceEffect::FireplaceEffect(StripController &stripController) : Effect(), strip(stripController)
{
  length = stripController.getLength();
}

void FireplaceEffect::step()
{
  for (int i = 0; i < length; i++)
  {
    setNewColor(i);
  }
  strip.show();
}

void FireplaceEffect::mode()
{
}

void FireplaceEffect::setNewColor(uint16_t index)
{
  uint32_t currentColor = strip.get(index);

  uint8_t red = currentColor >> 16;
  uint8_t green = currentColor >> 8;

  red = randomize(red, RedMin, RedMax);
  green = randomize(green, GreenMin, GreenMax);

  strip.set(index, red, green, 0);
}

uint8_t FireplaceEffect::randomize(uint8_t input, uint8_t lowerBound, uint8_t upperBound)
{
  int alterValue = random(-10, 11);
  input += alterValue;
  if (input < lowerBound || input > upperBound)
    input -= alterValue * 2;
  return input;
}