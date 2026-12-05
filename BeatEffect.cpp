#include "BeatEffect.h"

const uint8_t BeatEffect::colors[BEAT_COLOR_MODES][3] = {
    {255, 255, 255}, // white
    {255, 0, 0},     // red
    {0, 0, 255},     // blue
    {0, 255, 0}      // green
};

const uint8_t BeatEffect::sensitivity[BEAT_SENSITIVITY_MODES] = {100, 200, 300, 400};

BeatEffect::BeatEffect(StripController &stripController)
    : Effect(),
      strip(stripController),
      fastEnvelope(0),
      slowEnvelope(0),
      sensitivityMode(0),
      colorMode(0),
      flash(0),
      lastBeatMillis(0)
{
  length = stripController.getLength();
}

void BeatEffect::step()
{
  uint16_t amplitude = readAmplitude();
  uint16_t threshold = currentThreshold();
  unsigned long now = millis();

  bool rising = amplitude > fastEnvelope;
  if (amplitude > threshold && rising && now - lastBeatMillis >= BEAT_REFRACTORY_MS)
  {
    flash = BEAT_TRIGGER_LEVEL;
    lastBeatMillis = now;
  }

  fastEnvelope = (fastEnvelope * 3 + amplitude) / 4;
  slowEnvelope = (slowEnvelope * 31 + amplitude) / 32;

  render();
}

void BeatEffect::mode()
{
  sensitivityMode = (sensitivityMode + 1) % BEAT_SENSITIVITY_MODES;
}

void BeatEffect::aux()
{
  colorMode = (colorMode + 1) % BEAT_COLOR_MODES;
}

uint16_t BeatEffect::readAmplitude()
{
  uint16_t minValue = 1023;
  uint16_t maxValue = 0;

  for (uint8_t i = 0; i < BEAT_SAMPLES; i++)
  {
    uint16_t value = analogRead(BEAT_MIC_PIN);
    if (value < minValue)
      minValue = value;
    if (value > maxValue)
      maxValue = value;
    delayMicroseconds(BEAT_SAMPLE_INTERVAL_US);
  }

  return maxValue - minValue;
}

uint16_t BeatEffect::currentThreshold()
{
  uint32_t scaled = ((uint32_t)slowEnvelope * sensitivity[sensitivityMode]) / 100;
  return (uint16_t)scaled + BEAT_MIN_FLOOR;
}

void BeatEffect::render()
{
  uint8_t red = ((uint16_t)colors[colorMode][0] * flash) / 255;
  uint8_t green = ((uint16_t)colors[colorMode][1] * flash) / 255;
  uint8_t blue = ((uint16_t)colors[colorMode][2] * flash) / 255;

  for (uint16_t i = 0; i < length; i++)
  {
    strip.set(i, red, green, blue);
  }
  strip.show();

  if (flash > BEAT_DECAY)
    flash -= BEAT_DECAY;
  else
    flash = 0;
}
