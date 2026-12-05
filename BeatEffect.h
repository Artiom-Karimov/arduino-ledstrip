#ifndef EFFECT_H
#define EFFECT_H
#include "Effect.h"
#endif

#ifndef STRIP_CONTROLLER_H
#define STRIP_CONTROLLER_H
#include "StripController.h"
#endif

#define BEAT_MIC_PIN A0
#define BEAT_SAMPLES 32
#define BEAT_SAMPLE_INTERVAL_US 40
#define BEAT_REFRACTORY_MS 180
#define BEAT_DECAY 14
#define BEAT_TRIGGER_LEVEL 255
#define BEAT_MIN_FLOOR 4
#define BEAT_SENSITIVITY_MODES 4
#define BEAT_COLOR_MODES 4

class BeatEffect : public Effect
{
public:
  BeatEffect(StripController &stripController);
  void step() override;
  void mode() override;
  void aux() override;

protected:
  StripController &strip;
  uint16_t length;
  uint16_t fastEnvelope;
  uint16_t slowEnvelope;
  uint8_t sensitivityMode;
  uint8_t colorMode;
  uint8_t flash;
  unsigned long lastBeatMillis;

  uint16_t readAmplitude();
  uint16_t currentThreshold();
  void render();

  static const uint8_t colors[BEAT_COLOR_MODES][3];
  static const uint8_t sensitivity[BEAT_SENSITIVITY_MODES];
};
