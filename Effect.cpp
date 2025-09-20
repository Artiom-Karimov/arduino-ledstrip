#include "Effect.h"

Effect::Effect(int pixelsTotal, Adafruit_NeoPixel &strip): strip(strip) {
  length = pixelsTotal;
  pixels = new uint32_t[pixelsTotal];
  for (int i = 0; i < pixelsTotal; i++) {
    pixels[i] = 0;
  }
}

void Effect::apply() {
  for (int i = 0; i < length; i++) {
    strip.setPixelColor(i, pixels[i]);
  }
  strip.show();
}

void Effect::step() {}

void Effect::mode() {}