#include "LightEngine.h"

LightEngine::LightEngine(uint8_t pin, uint16_t count)
  : _pixels(count, pin, NEO_GRB + NEO_KHZ800) {
}

void LightEngine::begin() {
  _pixels.begin();
  _pixels.show();
}

void LightEngine::showColor(const RgbColor& color) {
  for (uint16_t i = 0; i < _pixels.numPixels(); ++i) {
    _pixels.setPixelColor(i, _pixels.Color(color.r, color.g, color.b));
  }
  _pixels.show();
}

RgbColor LightEngine::scaleColor(const RgbColor& color, uint8_t brightness) {
  RgbColor out;
  out.r = (uint16_t(color.r) * brightness) / 255;
  out.g = (uint16_t(color.g) * brightness) / 255;
  out.b = (uint16_t(color.b) * brightness) / 255;
  return out;
}

void LightEngine::off() {
  if (_pattern == LightPattern::OFF) {
    return;
  }

  _pattern = LightPattern::OFF;
  _color = {0, 0, 0};
  _intervalMs = 0;
  _blinkOn = false;
  showColor(_color);
}

void LightEngine::setSolid(const RgbColor& color) {
  if (_pattern == LightPattern::SOLID &&
      _color.r == color.r &&
      _color.g == color.g &&
      _color.b == color.b) {
    return;
  }

  _pattern = LightPattern::SOLID;
  _color = color;
  _intervalMs = 0;
  _blinkOn = false;
  showColor(_color);
}

void LightEngine::setBlink(const RgbColor& color, unsigned long intervalMs) {
  if (_pattern == LightPattern::BLINK &&
      _color.r == color.r &&
      _color.g == color.g &&
      _color.b == color.b &&
      _intervalMs == intervalMs) {
    return;
  }

  _pattern = LightPattern::BLINK;
  _color = color;
  _intervalMs = intervalMs;
  _lastStepMs = millis();
  _blinkOn = true;
  showColor(_color);
}

void LightEngine::setBreathe(const RgbColor& color, unsigned long cycleMs) {
  if (_pattern == LightPattern::BREATHE &&
      _color.r == color.r &&
      _color.g == color.g &&
      _color.b == color.b &&
      _intervalMs == cycleMs) {
    return;
  }

  _pattern = LightPattern::BREATHE;
  _color = color;
  _intervalMs = cycleMs;
  _lastStepMs = millis();
}

void LightEngine::update() {
  unsigned long now = millis();

  switch (_pattern) {
    case LightPattern::OFF:
      break;

    case LightPattern::SOLID:
      break;

    case LightPattern::BLINK:
      if (_intervalMs == 0) {
        showColor(_color);
        break;
      }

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