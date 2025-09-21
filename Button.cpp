#include "Button.h"

PullupButton::PullupButton(int pin, void (*callback)(void)) : pin(pin), callback(callback)
{
  previousState = HIGH;
}

void PullupButton::setup()
{
  pinMode(pin, INPUT_PULLUP);
}

void PullupButton::read()
{
  int state = digitalRead(pin);
  if (state == previousState)
  {
    return;
  }
  previousState = state;

  if (state == LOW)
  {
    callback();
  }
}
