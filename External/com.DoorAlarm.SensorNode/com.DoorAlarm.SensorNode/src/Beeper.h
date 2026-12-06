#pragma once
#include <Arduino.h>
#include "Types.h"

class Beeper {
public:
  explicit Beeper(uint8_t pin);

  void begin();
  void update();

  void stop();
  void play(BeepPattern pattern);

private:
  uint8_t _pin;
  BeepPattern _pattern = BeepPattern::NONE;

  bool _active = false;
  bool _outputOn = false;

  const unsigned int* _durations = nullptr;
  const unsigned int* _frequencies = nullptr;

  uint8_t _durationCount = 0;
  uint8_t _index = 0;
  unsigned long _stepStartedMs = 0;
  bool _repeat = false;

  void outputOn(unsigned int frequency);
  void outputOff();
  void loadPattern(BeepPattern pattern);
};