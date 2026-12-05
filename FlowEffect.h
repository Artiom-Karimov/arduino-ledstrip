#ifndef EFFECT_H
#define EFFECT_H
#include "Effect.h"
#endif

#ifndef STRIP_CONTROLLER_H
#define STRIP_CONTROLLER_H
#include "StripController.h"
#endif

#define FLOW_COLORS_TOTAL 6
#define MAX_FLOW_DELAY 12

class FlowEffect : public Effect
{
public:
  FlowEffect(StripController &stripController);
  void step() override;
  void mode() override;

protected:
  StripController &strip;
  uint16_t length;
  uint16_t selectedPixel;
  uint32_t colors[FLOW_COLORS_TOTAL];
  uint8_t selectedColor;
  uint8_t delayCounter;
  uint8_t pixelDelay;
  void nextPixel();
  void nextColor();
  bool checkPixelDelay();
};