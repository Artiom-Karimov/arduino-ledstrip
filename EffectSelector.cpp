#include "EffectSelector.h"

EffectSelector::EffectSelector(StripController &stripController) : Effect(), strip(stripController)
{
  effect = new FireplaceEffect(strip);
  currentEffect = FIREPLACE_INDEX;
  select(FIREPLACE_INDEX);
}

EffectSelector::~EffectSelector() {
  delete effect;
}

void EffectSelector::next() {
  currentEffect = (currentEffect + 1) % MAX_INDEX;
  select(currentEffect);
}

void EffectSelector::select(uint8_t index) {
  delete effect;

  switch (index)
  {
  case FIREPLACE_INDEX:
    effect = new FireplaceEffect(strip);
    break;
  case FLOW_INDEX:
    effect = new FlowEffect(strip);
    break;
  case FREEZE_INDEX:
  default:
    effect = new FreezeEffect(strip);
    break;
  }
}

void EffectSelector::step() {
  effect->step();
}

void EffectSelector::mode() {
  effect->mode();
}