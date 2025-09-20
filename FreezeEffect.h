#ifndef EFFECT_H
#define EFFECT_H
#include "Effect.h"
#endif

#define FREEZE_MODES 8

class FreezeEffect : public Effect
{
public:
  FreezeEffect(int pixelsTotal, Adafruit_NeoPixel &strip);
  void step() override;
  void mode() override;

protected:
  uint8_t currentMode;
  static const uint8_t modes[FREEZE_MODES][3];
};