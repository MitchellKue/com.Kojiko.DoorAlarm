#include "DoorSensor.h"

DoorSensor::DoorSensor(uint8_t pin, bool inverted, unsigned long debounceMs)
  : _pin(pin), _inverted(inverted), _debounceMs(debounceMs) {
}

void DoorSensor::begin() {
  pinMode(_pin, INPUT_PULLUP);

  _stableOpen = readRawOpen();
  _lastReportedOpen = _stableOpen;
  _lastRawOpen = _stableOpen;
  _lastRawChangeMs = millis();
}

bool DoorSensor::readRawOpen() const {
  bool level = digitalRead(_pin);

  if (_inverted) {
    level = !level;
  }

  return level;
}

void DoorSensor::update() {
  _changed = false;
  _roseOpen = false;
  _fellClosed = false;

  bool raw = readRawOpen();
  unsigned long now = millis();

  if (raw != _lastRawOpen) {
    _lastRawOpen = raw;
    _lastRawChangeMs = now;
  }

  if ((now - _lastRawChangeMs) >= _debounceMs) {
    if (_stableOpen != _lastRawOpen) {
      _stableOpen = _lastRawOpen;
      _changed = true;

      if (_stableOpen) {
        _roseOpen = true;
      } else {
        _fellClosed = true;
      }
    }
  }

  _lastReportedOpen = _stableOpen;
}

bool DoorSensor::isOpen() const {
  return _stableOpen;
}

bool DoorSensor::changed() const {
  return _changed;
}

bool DoorSensor::roseOpen() const {
  return _roseOpen;
}

bool DoorSensor::fellClosed() const {
  return _fellClosed;
}