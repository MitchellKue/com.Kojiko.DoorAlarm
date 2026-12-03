#include "LightEngine.h"

LightEngine::LightEngine(int pinR, int pinG, int pinB, bool commonAnode)
  : _pinR(pinR),
    _pinG(pinG),
    _pinB(pinB),
    _commonAnode(commonAnode),
    _pattern(LightPattern::OFF),
    _color{0, 0, 0},
    _blinkState(false),
    _intervalMs(200),
    _lastUpdateMs(0),
    _breatheValue(0),
    _breatheDirection(1) {
}

void LightEngine::begin() {
  pinMode(_pinR, OUTPUT);
  pinMode(_pinG, OUTPUT);
  pinMode(_pinB, OUTPUT);
  off();
}

void LightEngine::applyColor(uint8_t r, uint8_t g, uint8_t b) {
  if (_commonAnode) {
    r = 255 - r;
    g = 255 - g;
    b = 255 - b;
  }

  analogWrite(_pinR, r);
  analogWrite(_pinG, g);
  analogWrite(_pinB, b);
}

void LightEngine::off() {
  _pattern = LightPattern::OFF;
  applyColor(0, 0, 0);
}

void LightEngine::setSolid(RgbColor color) {
  _pattern = LightPattern::SOLID;
  _color = color;
  applyColor(color.r, color.g, color.b);
}

void LightEngine::setBlink(RgbColor color, unsigned long intervalMs) {
  _pattern = LightPattern::BLINK;
  _color = color;
  _intervalMs = intervalMs;
  _lastUpdateMs = 0;
  _blinkState = false;
}

void LightEngine::setBreathe(RgbColor color, unsigned long intervalMs) {
  _pattern = LightPattern::BREATHE;
  _color = color;
  _intervalMs = intervalMs;
  _lastUpdateMs = 0;
  _breatheValue = 0;
  _breatheDirection = 1;
}

void LightEngine::update() {
  unsigned long now = millis();

  switch (_pattern) {
    case LightPattern::OFF:
      break;

    case LightPattern::SOLID:
      break;

    case LightPattern::BLINK:
      if (now - _lastUpdateMs >= _intervalMs) {
        _lastUpdateMs = now;
        _blinkState = !_blinkState;

        if (_blinkState) {
          applyColor(_color.r, _color.g, _color.b);
        } else {
          applyColor(0, 0, 0);
        }
      }
      break;

    case LightPattern::BREATHE:
      if (now - _lastUpdateMs >= _intervalMs) {
        _lastUpdateMs = now;

        _breatheValue += _breatheDirection * 5;
        if (_breatheValue >= 255) {
          _breatheValue = 255;
          _breatheDirection = -1;
        } else if (_breatheValue <= 0) {
          _breatheValue = 0;
          _breatheDirection = 1;
        }

        uint8_t r = (_color.r * _breatheValue) / 255;
        uint8_t g = (_color.g * _breatheValue) / 255;
        uint8_t b = (_color.b * _breatheValue) / 255;
        applyColor(r, g, b);
      }
      break;
  }
}