// CommonTypes.h

#pragma once
#include <Arduino.h>

// Common types used across the project
// This file defines common data structures and enumerations that are shared across different modules of the project.

// rgbColor represents a color in RGB format with 8-bit values for red, green, and blue channels.
struct RgbColor {
  uint8_t r;
  uint8_t g;
  uint8_t b;
};

// SensorMode represents the operational mode of a sensor node.
enum class SensorMode : uint8_t {
  UNKNOWN = 0,
  ARMED = 1,
  BYPASS = 2,
  ALARM = 3
};

// BatteryState represents the state of the battery.
enum class BatteryState : uint8_t {
  UNKNOWN = 0,
  HEALTHY = 1,
  NORMAL = 2,
  LOW_BATTERY = 3,
  CRITICAL = 4
};

// LightPattern represents the pattern for the light.
enum class LightPattern : uint8_t {
  OFF = 0,
  SOLID = 1,
  BLINK = 2,
  BREATHE = 3
};

// BeepPattern represents the pattern for the beep.
enum class BeepPattern : uint8_t {
  NONE = 0,
  // system sound patterns
  BOOT = 1, // system boot sound pattern. 3 short beeps, 100 ms apart
  ALERT = 2,    // alert sound pattern. beep for 500 ms, pause for 500 ms, beep for 500 ms

  // door sound patterns
  DOOR_OPEN = 3, // door open sound pattern. 1 short beep, 100 ms
  DOOR_CLOSE = 4, // door close sound pattern. 1 short beep, 100 ms

  // sensor node mode sound patterns
  MODE_ARMED = 5, // mode armed sound pattern. 2 short beep, 100 ms
  MODE_BYPASS = 6, // mode bypass sound pattern. 2 short beep, 100 ms

  // feedback sound patterns
  BYPASS_CONFIRM_LONG = 7,  // bypass confirm sound pattern. 1 long beep, 2000 ms
  BATTERY_LOW = 8,  // battery low sound pattern. 2 short beeps, 100 ms apart
  TEST = 9  // test sound pattern. 1 short beep, 100 ms
};