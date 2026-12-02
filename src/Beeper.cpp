#include "Beeper.h"
#include "Config.h"

static const unsigned int PATTERN_BOOT[]        = {120, 70, 120};
static const unsigned int PATTERN_DOOR_OPEN[]   = {120};
static const unsigned int PATTERN_DOOR_CLOSE[]  = {80};
static const unsigned int PATTERN_MODE_ARMED[]  = {60};
static const unsigned int PATTERN_MODE_BYPASS[] = {70, 60, 70};
static const unsigned int PATTERN_TEST[]        = {60, 50, 60, 50, 60};
static const unsigned int PATTERN_ALERT[]       = {ALERT_ON_MS, ALERT_OFF_MS};

Beeper::Beeper(uint8_t pin)
  : _pin(pin) {
}

void Beeper::begin() {
  pinMode(_pin, OUTPUT);
  outputOff();
}

void Beeper::outputOn() {
  digitalWrite(_pin, HIGH);
  _outputOn = true;
}

void Beeper::outputOff() {
  digitalWrite(_pin, LOW);
  _outputOn = false;
}

void Beeper::stop() {
  _pattern = BeepPattern::NONE;
  _active = false;
  _durations = nullptr;
  _durationCount = 0;
  _index = 0;
  _repeat = false;
  outputOff();
}

void Beeper::loadPattern(BeepPattern pattern) {
  _pattern = pattern;
  _index = 0;
  _stepStartedMs = millis();
  _active = true;
  _repeat = false;

  switch (pattern) {
    case BeepPattern::NONE:
      stop();
      return;

    case BeepPattern::BOOT:
      _durations = PATTERN_BOOT;
      _durationCount = sizeof(PATTERN_BOOT) / sizeof(PATTERN_BOOT[0]);
      break;

    case BeepPattern::DOOR_OPEN:
      _durations = PATTERN_DOOR_OPEN;
      _durationCount = sizeof(PATTERN_DOOR_OPEN) / sizeof(PATTERN_DOOR_OPEN[0]);
      break;

    case BeepPattern::DOOR_CLOSE:
      _durations = PATTERN_DOOR_CLOSE;
      _durationCount = sizeof(PATTERN_DOOR_CLOSE) / sizeof(PATTERN_DOOR_CLOSE[0]);
      break;

    case BeepPattern::MODE_ARMED:
      _durations = PATTERN_MODE_ARMED;
      _durationCount = sizeof(PATTERN_MODE_ARMED) / sizeof(PATTERN_MODE_ARMED[0]);
      break;

    case BeepPattern::MODE_BYPASS:
      _durations = PATTERN_MODE_BYPASS;
      _durationCount = sizeof(PATTERN_MODE_BYPASS) / sizeof(PATTERN_MODE_BYPASS[0]);
      break;

    case BeepPattern::ALERT:
      _durations = PATTERN_ALERT;
      _durationCount = sizeof(PATTERN_ALERT) / sizeof(PATTERN_ALERT[0]);
      _repeat = true;
      break;

    case BeepPattern::TEST:
      _durations = PATTERN_TEST;
      _durationCount = sizeof(PATTERN_TEST) / sizeof(PATTERN_TEST[0]);
      break;
  }

  if (_durationCount > 0) {
    if ((_index % 2) == 0) {
      outputOn();
    } else {
      outputOff();
    }
  }
}

void Beeper::play(BeepPattern pattern) {
  if (pattern == BeepPattern::ALERT) {
    if (_pattern == BeepPattern::ALERT && _active) {
      return;
    }
  }

  loadPattern(pattern);
}

void Beeper::update() {
  if (!_active || _durations == nullptr || _durationCount == 0) {
    return;
  }

  unsigned long now = millis();
  unsigned long stepDuration = _durations[_index];

  if (now - _stepStartedMs < stepDuration) {
    return;
  }

  _index++;
  _stepStartedMs = now;

  if (_index >= _durationCount) {
    if (_repeat) {
      _index = 0;
    } else {
      stop();
      return;
    }
  }

  if ((_index % 2) == 0) {
    outputOn();
  } else {
    outputOff();
  }
}