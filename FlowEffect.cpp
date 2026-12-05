#include "FlowEffect.h"

FlowEffect::FlowEffect(StripController &stripController)
    : strip(stripController),
      selectedPixel(0),
      selectedColor(0),
      delayCounter(0),
      pixelDelay(1),
      colors()
{
  length = stripController.getLength();

  colors[0] = 0xFF0000; // Red
  colors[1] = 0x0000FF; // Blue
  colors[2] = 0xFF9900; // Orange
  colors[3] = 0x00FF00; // Green
  colors[4] = 0xFF00FF; // Magenta
  colors[5] = 0x0099FF; // Cyan
}

void FlowEffect::step()
{
  if (shouldSkipSlow())
    return;

  strip.set(selectedPixel, colors[selectedColor]);
  nextPixel();
  strip.show();
}

void FlowEffect::mode()
{
  if (++pixelDelay > MAX_FLOW_DELAY)
  {
    pixelDelay = 1;
  }
}

void FlowEffect::nextPixel()
{
  if (checkPixelDelay())
    return;

  selectedPixel++;
  if (selectedPixel >= length)
  {
    selectedPixel = 0;
    nextColor();
  }
}

bool FlowEffect::checkPixelDelay()
{
  if (delayCounter < pixelDelay)
  {
    delayCounter++;
    return true;
  }
  delayCounter = 0;
  return false;
}

void FlowEffect::nextColor()
{
  if (++selectedColor >= FLOW_COLORS_TOTAL)
  {
    selectedColor = 0;
  }
}
