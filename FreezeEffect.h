#ifndef EFFECT_H
#define EFFECT_H
#include "Effect.h"
#endif

#ifndef ADAFRUIT_NEO_PIXEL_H
#define ADAFRUIT_NEO_PIXEL_H
#include <Adafruit_NeoPixel.h>
#endif

#ifndef STRIP_CONTROLLER_H
#define STRIP_CONTROLLER_H
#include "StripController.h"
#endif

#define FREEZE_MODES 8

class FreezeEffect : public Effect
{
public:
  FreezeEffect(StripController &stripController);
  void step() override;
  void mode() override;

protected:
  StripController &strip;
  uint16_t length;
  uint8_t currentMode;
  static const uint8_t modes[FREEZE_MODES][3];
};