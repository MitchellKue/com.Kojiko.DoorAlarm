#pragma once

#include <Arduino.h>
#include "CommonTypes.h"

class Beeper {
public:
  explicit Beeper(uint8_t pin);

  void begin();
  void play(BeepPattern pattern);
  void stop();
  void update();

private:
  void loadPattern(BeepPattern pattern);
  void outputOn(unsigned int frequency);
  void outputOff();

  uint8_t _pin;

  BeepPattern _pattern = BeepPattern::NONE;
  const unsigned int* _durations = nullptr;
  const unsigned int* _frequencies = nullptr;
  uint8_t _durationCount = 0;
  uint8_t _index = 0;
  bool _repeat = false;
  bool _active = false;
  bool _outputOn = false;
  unsigned long _stepStartedMs = 0;
};