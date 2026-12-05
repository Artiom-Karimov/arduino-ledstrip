#ifndef EFFECT_H
#define EFFECT_H
#include "Effect.h"
#endif

#ifndef STRIP_CONTROLLER_H
#define STRIP_CONTROLLER_H
#include "StripController.h"
#endif

#ifndef FIREPLACE_EFFECT_H
#define FIREPLACE_EFFECT_H
#include "FireplaceEffect.h"
#endif

#ifndef FLOW_EFFECT_H
#define FLOW_EFFECT_H
#include "FlowEffect.h"
#endif

#ifndef FREEZE_EFFECT_H
#define FREEZE_EFFECT_H
#include "FreezeEffect.h"
#endif

#ifndef RANDOM_JUMP_EFFECT_H
#define RANDOM_JUMP_EFFECT_H
#include "RandomJumpEffect.h"
#endif

#ifndef BEAT_EFFECT_H
#define BEAT_EFFECT_H
#include "BeatEffect.h"
#endif

#define FIREPLACE_INDEX 0
#define FLOW_INDEX 1
#define FREEZE_INDEX 2
#define RANDOM_JUMP_INDEX 3
#define BEAT_INDEX 4
#define MAX_INDEX BEAT_INDEX

class EffectSelector : public Effect {
  public:
    EffectSelector(StripController &stripController);
    ~EffectSelector();
    void next();
    void step() override;
    void mode() override;
    void aux() override;

  private:
    StripController &strip;
    Effect *effect;
    uint8_t currentEffect;
    void select(uint8_t index);
};