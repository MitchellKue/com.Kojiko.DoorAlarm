#pragma once
#include <Arduino.h>

class Button {
public:
  Button(uint8_t pin, bool inverted, unsigned long debounceMs);

  void begin();
  void update();

  bool isPressed() const;
  bool wasPressed();

private:
  uint8_t _pin;
  bool _inverted;
  unsigned long _debounceMs;

  bool _stablePressed = false;
  bool _lastRawPressed = false;
  bool _pressedEvent = false;
  unsigned long _lastRawChangeMs = 0;

  bool readRawPressed() const;
};