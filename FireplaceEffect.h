#ifndef EFFECT_H
#define EFFECT_H
#include "Effect.h"
#endif

#ifndef STRIP_CONTROLLER_H
#define STRIP_CONTROLLER_H
#include "StripController.h"
#endif

#define RedMin 127
#define RedMax 255
#define GreenMin 0
#define GreenMax 40

class FireplaceEffect : public Effect
{
public:
  FireplaceEffect(StripController &stripController);
  void step() override;
  void mode() override;

protected:
  StripController &strip;
  uint16_t length;
  uint8_t currentMode;
  void setNewColor(uint16_t index);
  uint32_t randomizeColor(uint32_t currentColor);
  uint8_t randomize(uint8_t input, uint8_t lowerBound, uint8_t upperBound);
};