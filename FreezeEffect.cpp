#include "FreezeEffect.h"

FreezeEffect::FreezeEffect(int pixelsTotal, Adafruit_NeoPixel &strip) : Effect(pixelsTotal, strip) {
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
  for (int i = 0; i < length; i++) {
    pixels[i] = strip.Color(modes[currentMode][0], modes[currentMode][1], modes[currentMode][2]);
  }
  apply();
}

void FreezeEffect::mode() {
  currentMode = (currentMode + 1) % FREEZE_MODES;
}