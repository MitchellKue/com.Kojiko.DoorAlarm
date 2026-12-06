#pragma once

#include <Arduino.h>
#include <RadioProtocol.h>

struct SensorState {
  SensorMode mode = SensorMode::ARMED;
  bool doorOpen = false;
  float batteryVoltage = 4.05f;
  BatteryState batteryState = BatteryState::HEALTHY;
  uint32_t sequenceNumber = 0;
};