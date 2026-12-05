#include "FreezeEffect.h"

FreezeEffect::FreezeEffect(StripController &stripController) : Effect(), strip(stripController)
{
  length = strip.getLength();
  currentMode = 0;
}

const uint8_t FreezeEffect::modes[FREEZE_MODES][3] = {
    {255, 255, 255}, // white
    {148, 0, 211},   // purple
    {75, 0, 130},    // violet
    {0, 0, 255},     // blue
    {0, 255, 0},     // green
    {255, 255, 0},   // yellow
    {255, 127, 0},   // orange
    {255, 0, 0}      // red
};

void FreezeEffect::step() {
  if (shouldSkipSlow())
    return;

  for (int i = 0; i < length; i++) {
    strip.set(i, modes[currentMode][0], modes[currentMode][1], modes[currentMode][2]);
  }
  strip.show();
}

void FreezeEffect::mode() {
  currentMode = (currentMode + 1) % FREEZE_MODES;
}