#pragma once
#include "../Types.h"

class IStatusSource {
public:
  virtual ~IStatusSource() = default;

  virtual DeviceMode currentMode() const = 0;
  virtual bool isDoorOpen() const = 0;
  virtual float batteryVoltage() const = 0;
};