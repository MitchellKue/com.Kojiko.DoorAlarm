#pragma once
#include <Arduino.h>
#include "Types.h"

class BatterySensor {
public:
  explicit BatterySensor(int analogPin);

  void begin();
  float readVoltage() const;
  BatteryState readState() const;

private:
  int _analogPin;
};