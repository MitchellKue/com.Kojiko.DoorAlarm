#pragma once
#include <Arduino.h>

class DoorSensor {
public:
  DoorSensor(uint8_t pin, bool inverted, unsigned long debounceMs);

  void begin();
  void update();

  bool isOpen() const;
  bool changed() const;
  bool roseOpen() const;
  bool fellClosed() const;

private:
  uint8_t _pin;
  bool _inverted;
  unsigned long _debounceMs;

  bool _stableOpen = false;
  bool _lastReportedOpen = false;
  bool _changed = false;
  bool _roseOpen = false;
  bool _fellClosed = false;

  bool _lastRawOpen = false;
  unsigned long _lastRawChangeMs = 0;

  bool readRawOpen() const;
};