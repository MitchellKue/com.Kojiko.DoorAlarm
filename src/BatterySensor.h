#pragma once
#include <Arduino.h>

class BatterySensor {
public:
  explicit BatterySensor(int analogPin);

  void begin();
  float readVoltage() const;

private:
  int _analogPin;
};