#pragma once
#include <Arduino.h>

struct RgbColor {
  uint8_t r;
  uint8_t g;
  uint8_t b;
};

enum class DeviceMode {
  ARMED,
  BYPASS,
  ALARM
};

enum class LightPattern {
  OFF,
  SOLID,
  BLINK,
  BREATHE
};

enum class BeepPattern {
  NONE,
  BOOT,
  DOOR_OPEN,
  DOOR_CLOSE,
  MODE_ARMED,
  MODE_BYPASS,
  ALERT,
  TEST
};