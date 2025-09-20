#ifndef EFFECT_H
#define EFFECT_H
#include "Effect.h"
#endif

#define RedMin 127
#define RedMax 255
#define GreenMin 0
#define GreenMax 40

class FireplaceEffect : public Effect
{
public:
  FireplaceEffect(int pixelsTotal, Adafruit_NeoPixel &strip);
  void step() override;
  void mode() override;

protected:
  uint8_t currentMode;
  uint32_t getNewColor(uint16_t index);
  uint32_t randomizeColor(uint32_t currentColor);
  uint8_t randomize(uint8_t input, uint8_t lowerBound, uint8_t upperBound);
};