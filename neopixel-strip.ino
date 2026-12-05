#ifndef ADAFRUIT_NEO_PIXEL_H
#define ADAFRUIT_NEO_PIXEL_H
#include <Adafruit_NeoPixel.h>
#endif

#ifndef EFFECT_SELECTOR_H
#define EFFECT_SELECTOR_H
#include "EffectSelector.h"
#endif

#ifndef STRIP_CONTROLLER_H
#define STRIP_CONTROLLER_H
#include "StripController.h"
#endif

#define STRIP_PIN 3
#define LEDS_COUNT 19

#define EFFECT_BUTTON 2
#define MODE_BUTTON 4
#define AUX_BUTTON 7

// sudo setfacl -m u:artiom:rw /dev/ttyACM0

Adafruit_NeoPixel strip = Adafruit_NeoPixel(LEDS_COUNT, STRIP_PIN, NEO_GRB + NEO_KHZ800);
StripController controller = StripController(strip);
EffectSelector effects = EffectSelector(controller);

int effectButtonState = HIGH;
int modeButtonState = HIGH;
int auxButtonState = HIGH;

void setup() {
  strip.begin();
  pinMode(EFFECT_BUTTON, INPUT_PULLUP);
  pinMode(MODE_BUTTON, INPUT_PULLUP);
  pinMode(AUX_BUTTON, INPUT_PULLUP);
}

void loop() {
  readEffectButton();
  readModeButton();
  readAuxButton();
  effects.step();
  delay(20);
}

void readEffectButton() {
  int state = digitalRead(EFFECT_BUTTON);
  if (state == effectButtonState) return;

  effectButtonState = state;
  if (state == LOW) {
    effects.next();
  }
}

void readModeButton() {
  int state = digitalRead(MODE_BUTTON);
  if (state == modeButtonState)
    return;

  modeButtonState = state;
  if (state == LOW)
  {
    effects.mode();
  }
}

void readAuxButton() {
  int state = digitalRead(AUX_BUTTON);
  if (state == auxButtonState)
    return;

  auxButtonState = state;
  if (state == LOW)
  {
    effects.aux();
  }
}
