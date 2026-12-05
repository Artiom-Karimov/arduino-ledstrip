#include <stdint.h>

#define EFFECT_SLOWDOWN 2

class Effect
{
  public:
    virtual ~Effect() {}
    virtual void step() = 0;
    virtual void mode() = 0;
    virtual void aux() {}

  protected:
    uint8_t slowCounter = 0;

    bool shouldSkipSlow()
    {
      if (++slowCounter < EFFECT_SLOWDOWN)
        return true;

      slowCounter = 0;
      return false;
    }
};
