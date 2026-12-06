#include "Beeper.h"
#include "Config.h"

static const unsigned int PATTERN_BOOT[]               = {120, 70, 120};
static const unsigned int FREQ_BOOT[]                  = {1200, 0, 1800};

static const unsigned int PATTERN_DOOR_OPEN[]          = {120};
static const unsigned int FREQ_DOOR_OPEN[]             = {1400};

static const unsigned int PATTERN_DOOR_CLOSE[]         = {80};
static const unsigned int FREQ_DOOR_CLOSE[]            = {900};

static const unsigned int PATTERN_MODE_ARMED[]         = {60};
static const unsigned int FREQ_MODE_ARMED[]            = {2000};

static const unsigned int PATTERN_MODE_BYPASS[]        = {70, 60, 70};
static const unsigned int FREQ_MODE_BYPASS[]           = {1000, 0, 1500};

static const unsigned int PATTERN_BYPASS_CONFIRM_LONG[] = {3000};
static const unsigned int FREQ_BYPASS_CONFIRM_LONG[]    = {1200};

static const unsigned int PATTERN_BATTERY_LOW[]        = {70, 55, 70};
static const unsigned int FREQ_BATTERY_LOW[]           = {1350, 0, 1350};

static const unsigned int PATTERN_TEST[]               = {60, 50, 60, 50, 60};
static const unsigned int FREQ_TEST[]                  = {1000, 0, 1500, 0, 2000};

// Siren-style repeating alert
static const unsigned int PATTERN_ALERT[]              = {180, 80, 180, 80, 180, 120};
static const unsigned int FREQ_ALERT[]                 = {1000, 0, 1400, 0, 1800, 0};

Beeper::Beeper(uint8_t pin)
  : _pin(pin) {
}

void Beeper::begin() {
  pinMode(_pin, OUTPUT);
  outputOff();
}

void Beeper::outputOn(unsigned int frequency) {
  if (frequency == 0) {
    noTone(_pin);
    _outputOn = false;
    return;
  }

  tone(_pin, frequency);
  _outputOn = true;
}

void Beeper::outputOff() {
  noTone(_pin);
  _outputOn = false;
}

void Beeper::stop() {
  _pattern = BeepPattern::NONE;
  _active = false;
  _durations = nullptr;
  _frequencies = nullptr;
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
  _durations = nullptr;
  _frequencies = nullptr;
  _durationCount = 0;

  switch (pattern) {
    case BeepPattern::NONE:
      stop();
      return;

    case BeepPattern::BOOT:
      _durations = PATTERN_BOOT;
      _frequencies = FREQ_BOOT;
      _durationCount = sizeof(PATTERN_BOOT) / sizeof(PATTERN_BOOT[0]);
      break;

    case BeepPattern::DOOR_OPEN:
      _durations = PATTERN_DOOR_OPEN;
      _frequencies = FREQ_DOOR_OPEN;
      _durationCount = sizeof(PATTERN_DOOR_OPEN) / sizeof(PATTERN_DOOR_OPEN[0]);
      break;

    case BeepPattern::DOOR_CLOSE:
      _durations = PATTERN_DOOR_CLOSE;
      _frequencies = FREQ_DOOR_CLOSE;
      _durationCount = sizeof(PATTERN_DOOR_CLOSE) / sizeof(PATTERN_DOOR_CLOSE[0]);
      break;

    case BeepPattern::MODE_ARMED:
      _durations = PATTERN_MODE_ARMED;
      _frequencies = FREQ_MODE_ARMED;
      _durationCount = sizeof(PATTERN_MODE_ARMED) / sizeof(PATTERN_MODE_ARMED[0]);
      break;

    case BeepPattern::MODE_BYPASS:
      _durations = PATTERN_MODE_BYPASS;
      _frequencies = FREQ_MODE_BYPASS;
      _durationCount = sizeof(PATTERN_MODE_BYPASS) / sizeof(PATTERN_MODE_BYPASS[0]);
      break;

    case BeepPattern::BYPASS_CONFIRM_LONG:
      _durations = PATTERN_BYPASS_CONFIRM_LONG;
      _frequencies = FREQ_BYPASS_CONFIRM_LONG;
      _durationCount = sizeof(PATTERN_BYPASS_CONFIRM_LONG) / sizeof(PATTERN_BYPASS_CONFIRM_LONG[0]);
      break;

    case BeepPattern::BATTERY_LOW:
      _durations = PATTERN_BATTERY_LOW;
      _frequencies = FREQ_BATTERY_LOW;
      _durationCount = sizeof(PATTERN_BATTERY_LOW) / sizeof(PATTERN_BATTERY_LOW[0]);
      break;

    case BeepPattern::ALERT:
      _durations = PATTERN_ALERT;
      _frequencies = FREQ_ALERT;
      _durationCount = sizeof(PATTERN_ALERT) / sizeof(PATTERN_ALERT[0]);
      _repeat = true;
      break;

    case BeepPattern::TEST:
      _durations = PATTERN_TEST;
      _frequencies = FREQ_TEST;
      _durationCount = sizeof(PATTERN_TEST) / sizeof(PATTERN_TEST[0]);
      break;
  }

  if (_durationCount > 0 && _frequencies != nullptr) {
    unsigned int freq = _frequencies[_index];
    if (freq > 0) {
      outputOn(freq);
    } else {
      outputOff();
    }
  } else {
    stop();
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
  if (!_active || _durations == nullptr || _frequencies == nullptr || _durationCount == 0) {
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

  unsigned int freq = _frequencies[_index];
  if (freq > 0) {
    outputOn(freq);
  } else {
    outputOff();
  }
}