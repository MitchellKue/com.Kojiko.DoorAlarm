#include "LightEngineNeo.h"

LightEngineNeo::LightEngineNeo(uint8_t pin, uint16_t count)
  : _pixels(count, pin, NEO_GRB + NEO_KHZ800) {
}

void LightEngineNeo::begin() {
  _pixels.begin();
  _pixels.show();
}

void LightEngineNeo::showColor(const RgbColor& color) {
  for (uint16_t i = 0; i < _pixels.numPixels(); ++i) {
    _pixels.setPixelColor(i, _pixels.Color(color.r, color.g, color.b));
  }
  _pixels.show();
}

RgbColor LightEngineNeo::scaleColor(const RgbColor& color, uint8_t brightness) {
  RgbColor out;
  out.r = (uint16_t(color.r) * brightness) / 255;
  out.g = (uint16_t(color.g) * brightness) / 255;
  out.b = (uint16_t(color.b) * brightness) / 255;
  return out;
}

void LightEngineNeo::off() {
  _pattern = LightPattern::OFF;
  showColor({0, 0, 0});
}

void LightEngineNeo::setSolid(const RgbColor& color) {
  _pattern = LightPattern::SOLID;
  _color = color;
  showColor(_color);
}

void LightEngineNeo::setBlink(const RgbColor& color, unsigned long intervalMs) {
  _pattern = LightPattern::BLINK;
  _color = color;
  _intervalMs = intervalMs;
  _lastStepMs = millis();
  _blinkOn = true;
  showColor(_color);
}

void LightEngineNeo::setBreathe(const RgbColor& color, unsigned long cycleMs) {
  _pattern = LightPattern::BREATHE;
  _color = color;
  _intervalMs = cycleMs;
  _lastStepMs = millis();
}

void LightEngineNeo::update() {
  unsigned long now = millis();

  switch (_pattern) {
    case LightPattern::OFF:
      break;

    case LightPattern::SOLID:
      break;

    case LightPattern::BLINK:
      if (now - _lastStepMs >= _intervalMs) {
        _lastStepMs = now;
        _blinkOn = !_blinkOn;
        showColor(_blinkOn ? _color : RgbColor{0, 0, 0});
      }
      break;

    case LightPattern::BREATHE: {
      if (_intervalMs == 0) {
        showColor(_color);
        break;
      }

      unsigned long phase = now % _intervalMs;
      unsigned long half = _intervalMs / 2;
      uint8_t brightness = 0;

      if (half == 0) {
        brightness = 255;
      } else if (phase < half) {
        brightness = (phase * 255UL) / half;
      } else {
        brightness = ((_intervalMs - phase) * 255UL) / half;
      }

      showColor(scaleColor(_color, brightness));
      break;
    }
  }
}