#include "Button.h"

Button::Button(uint8_t pin, bool inverted, unsigned long debounceMs)
  : _pin(pin), _inverted(inverted), _debounceMs(debounceMs) {
}

void Button::begin() {
  pinMode(_pin, INPUT_PULLUP);

  _stablePressed = readRawPressed();
  _lastRawPressed = _stablePressed;
  _lastRawChangeMs = millis();
}

bool Button::readRawPressed() const {
  bool level = digitalRead(_pin);

  if (_inverted) {
    level = !level;
  }

  return level;
}

void Button::update() {
  _pressedEvent = false;

  bool raw = readRawPressed();
  unsigned long now = millis();

  if (raw != _lastRawPressed) {
    _lastRawPressed = raw;
    _lastRawChangeMs = now;
  }

  if ((now - _lastRawChangeMs) >= _debounceMs) {
    if (_stablePressed != _lastRawPressed) {
      _stablePressed = _lastRawPressed;

      if (_stablePressed) {
        _pressedEvent = true;
      }
    }
  }
}

bool Button::isPressed() const {
  return _stablePressed;
}

bool Button::wasPressed() {
  if (_pressedEvent) {
    _pressedEvent = false;
    return true;
  }
  return false;
}