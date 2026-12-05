#ifndef EFFECT_H
#define EFFECT_H
#include "Effect.h"
#endif

#ifndef STRIP_CONTROLLER_H
#define STRIP_CONTROLLER_H
#include "StripController.h"
#endif

#define RANDOM_JUMP_COLORS_TOTAL 18
#define RANDOM_JUMP_MODES_TOTAL 5
#define RANDOM_JUMP_FULL 0
#define RANDOM_JUMP_WARM 1
#define RANDOM_JUMP_GREEN 2
#define RANDOM_JUMP_COLD 3
#define RANDOM_JUMP_BLUE 4
#define RANDOM_JUMP_DEFAULT_MULTIPLIER 5
#define RANDOM_JUMP_MAX_MULTIPLIER 50
#define RANDOM_JUMP_MULTIPLIER_STEP 5

class RandomJumpEffect : public Effect
{
public:
  RandomJumpEffect(StripController &stripController);
  void step() override;
  void mode() override;
  void aux() override;

protected:
  struct ColorRange
  {
    uint8_t start;
    uint8_t end;
  };

  StripController &strip;
  uint16_t length;
  uint8_t currentMode;
  uint8_t stepCounter;
  uint8_t stepMultiplier;

  uint8_t randomColorIndex();
  static const uint32_t colors[RANDOM_JUMP_COLORS_TOTAL];
  static const ColorRange modeRanges[RANDOM_JUMP_MODES_TOTAL];
};
