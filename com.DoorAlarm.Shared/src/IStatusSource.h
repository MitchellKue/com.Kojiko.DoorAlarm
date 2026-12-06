#pragma once
#include "../Shared/src/CommonTypes.h"

class IStatusSource {
public:
  virtual ~IStatusSource() = default;

  virtual SensorMode currentMode() const = 0;
  virtual bool isDoorOpen() const = 0;
  virtual float batteryVoltage() const = 0;
};