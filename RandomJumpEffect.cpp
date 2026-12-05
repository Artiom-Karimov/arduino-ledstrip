#include "RandomJumpEffect.h"

const uint32_t RandomJumpEffect::colors[RANDOM_JUMP_COLORS_TOTAL] = {
    0xFF0000, 0xFF5500, 0xFFAA00, 0xFFFF00,
    0xAAFF00, 0x55FF00, 0x00FF00, 0x00FF55,
    0x00FFAA, 0x00FFFF, 0x00AAFF, 0x0055FF,
    0x0000FF, 0x5500FF, 0xAA00FF, 0xFF00FF,
    0xFF00AA, 0xFF0055};

const RandomJumpEffect::ColorRange RandomJumpEffect::modeRanges[RANDOM_JUMP_MODES_TOTAL] = {
    {0, 17},
    {0, 3},
    {4, 9},
    {6, 15},
    {9, 15}};

RandomJumpEffect::RandomJumpEffect(StripController &stripController)
    : Effect(),
      strip(stripController),
      currentMode(RANDOM_JUMP_FULL),
      stepCounter(0),
      stepMultiplier(RANDOM_JUMP_DEFAULT_MULTIPLIER)
{
  length = stripController.getLength();
}

void RandomJumpEffect::step()
{
  if (shouldSkipSlow())
    return;

  if (++stepCounter < stepMultiplier)
    return;

  stepCounter = 0;

  uint16_t index = random(length);
  uint8_t colorIndex = randomColorIndex();

  strip.set(index, colors[colorIndex]);
  strip.show();
}

void RandomJumpEffect::mode()
{
  currentMode = (currentMode + 1) % RANDOM_JUMP_MODES_TOTAL;
}

void RandomJumpEffect::aux()
{
  stepMultiplier += RANDOM_JUMP_MULTIPLIER_STEP;
  if (stepMultiplier > RANDOM_JUMP_MAX_MULTIPLIER)
    stepMultiplier = RANDOM_JUMP_DEFAULT_MULTIPLIER;
}

uint8_t RandomJumpEffect::randomColorIndex()
{
  uint8_t start = modeRanges[currentMode].start;
  uint8_t end = modeRanges[currentMode].end;
  return start + random(end - start + 1);
}
