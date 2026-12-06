#pragma once
#include <Arduino.h>
#include "Types.h"

class LightEngine {
public:
  LightEngine(int pinR, int pinG, int pinB, bool commonAnode);

  void begin();
  void update();

  void off();
  void setSolid(RgbColor color);
  void setBlink(RgbColor color, unsigned long intervalMs);
  void setBreathe(RgbColor color, unsigned long intervalMs);

private:
  int _pinR;
  int _pinG;
  int _pinB;
  bool _commonAnode;

  LightPattern _pattern;
  RgbColor _color;

  bool _blinkState;
  unsigned long _intervalMs;
  unsigned long _lastUpdateMs;

  int _breatheValue;
  int _breatheDirection;

  void applyColor(uint8_t r, uint8_t g, uint8_t b);
};