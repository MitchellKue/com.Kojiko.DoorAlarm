#pragma once
#include "Types.h"

class ILightEngine {
public:
  virtual ~ILightEngine() = default;

  virtual void begin() = 0;
  virtual void update() = 0;

  virtual void off() = 0;
  virtual void setSolid(const RgbColor& color) = 0;
  virtual void setBlink(const RgbColor& color, unsigned long intervalMs) = 0;
  virtual void setBreathe(const RgbColor& color, unsigned long cycleMs) = 0;
};