#pragma once

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "commonTypes.h"

class LightEngine {
public:
  explicit LightEngine(uint8_t pin, uint16_t count = 1);

  void begin();
  void update();

  void off();
  void setSolid(const RgbColor& color);
  void setBlink(const RgbColor& color, unsigned long intervalMs);
  void setBreathe(const RgbColor& color, unsigned long cycleMs);

private:
  void showColor(const RgbColor& color);
  RgbColor scaleColor(const RgbColor& color, uint8_t brightness);

  Adafruit_NeoPixel _pixels;

  LightPattern _pattern = LightPattern::OFF;
  RgbColor _color = {0, 0, 0};

  unsigned long _intervalMs = 0;
  unsigned long _lastStepMs = 0;
  bool _blinkOn = false;
};