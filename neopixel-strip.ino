#include <Adafruit_NeoPixel.h>
#include "FireplaceEffect.h"

#define STRIP_PIN 3
#define LEDS_COUNT 30
#define EFFECTS_TOTAL 2

// sudo setfacl -m u:artiom:rw /dev/ttyACM0

Adafruit_NeoPixel strip = Adafruit_NeoPixel(LEDS_COUNT, STRIP_PIN, NEO_GRB + NEO_KHZ800);

FireplaceEffect fireplace = FireplaceEffect(LEDS_COUNT, &strip);

void setup() {
  strip.begin();
}

void loop() {
  strip.setPixelColor(0, strip.Color(255, 255, 255));
  strip.show();
  // fireplace.step();
  delay(20);
}
