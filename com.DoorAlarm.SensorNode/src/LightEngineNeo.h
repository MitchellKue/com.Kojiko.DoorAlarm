#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "ILightEngine.h"
#include "Types.h"

class LightEngineNeo : public ILightEngine {
public:
  LightEngineNeo(uint8_t pin, uint16_t count);

  void begin() override;
  void update() override;

  void off() override;
  void setSolid(const RgbColor& color) override;
  void setBlink(const RgbColor& color, unsigned long intervalMs) override;
  void setBreathe(const RgbColor& color, unsigned long cycleMs) override;

private:
  Adafruit_NeoPixel _pixels;

  LightPattern _pattern = LightPattern::OFF;
  RgbColor _color = {0, 0, 0};
  unsigned long _intervalMs = 500;
  unsigned long _lastStepMs = 0;
  bool _blinkOn = false;

  void showColor(const RgbColor& color);
  RgbColor scaleColor(const RgbColor& color, uint8_t brightness);
};