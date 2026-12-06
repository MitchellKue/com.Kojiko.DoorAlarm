#include "SensorAlarmLogic.h"
#include "../SensorConfig.h"

#include <BatterySensor.h>
#include <Button.h>
#include <LightEngine.h>
#include <SharedColors.h>

namespace {
BatteryState toSharedBatteryState(BatterySensor::State state) {
  switch (state) {
    case BatterySensor::State::HEALTHY:
      return BatteryState::HEALTHY;
      case BatterySensor::State::NORMAL:
      return BatteryState::NORMAL;
    case BatterySensor::State::LOW_BATTERY:
      return BatteryState::LOW_BATTERY;
    case BatterySensor::State::CRITICAL:
      return BatteryState::CRITICAL;
    default:
      return BatteryState::UNKNOWN;
  }
}
}  // namespace

SensorAlarmLogic::SensorAlarmLogic(
  Button& doorInput,
  Button& bypassButton,
  Beeper& beeper,
  LightEngine& light,
  BatterySensor& battery
)
  : _doorInput(doorInput),
    _bypassButton(bypassButton),
    _beeper(beeper),
    _light(light),
    _battery(battery) {
}

void SensorAlarmLogic::begin() {
  _doorInput.begin();
  _bypassButton.begin();
  _beeper.begin();
  _light.begin();
  _battery.begin();

  _batteryState = toSharedBatteryState(_battery.readState());
  _lastBatteryReminderMs = millis();

  _beeper.play(BeepPattern::BOOT);
  _light.setSolid(COLOR_BLUE);
  delay(200);

  if (_doorInput.isPressed()) {
    enterAlarm();
  } else {
    enterArmed(false);
  }

  markStateChanged();
}

void SensorAlarmLogic::update() {
  _doorInput.update();
  _bypassButton.update();

  handleButtonEvents();
  handleDoorEvents();
  updateBypassTimeout();
  updateBatteryState();

  _beeper.update();
  _light.update();
}

SensorMode SensorAlarmLogic::currentMode() const {
  return _mode;
}

bool SensorAlarmLogic::isDoorOpen() const {
  return _doorInput.isPressed();
}

float SensorAlarmLogic::batteryVoltage() const {
  return _battery.readVoltage();
}

BatteryState SensorAlarmLogic::currentBatteryState() const {
  return _batteryState;
}

bool SensorAlarmLogic::consumeStateChanged() {
  bool changed = _stateChanged;
  _stateChanged = false;
  return changed;
}

void SensorAlarmLogic::markStateChanged() {
  _stateChanged = true;
}

void SensorAlarmLogic::setMode(SensorMode mode) {
  if (_mode == mode) {
    return;
  }

  _mode = mode;
  applyIndicators();
  markStateChanged();
}

void SensorAlarmLogic::applyIndicators() {
  if (_mode == SensorMode::ALARM) {
    _light.setBlink(COLOR_RED, 180);
    return;
  }

  if (_mode == SensorMode::BYPASS) {
    _light.setBlink(COLOR_BLUE, 70);
    return;
  }

  if (_batteryState == BatteryState::LOW_BATTERY ||
      _batteryState == BatteryState::CRITICAL) {
    _light.setBreathe(COLOR_AMBER, 1500);
    return;
  }

  _light.setSolid(COLOR_GREEN);
}

void SensorAlarmLogic::enterArmed(bool playTone) {
  _beeper.stop();

  if (_doorInput.isPressed()) {
    enterAlarm();
    return;
  }

  setMode(SensorMode::ARMED);

  if (playTone) {
    _beeper.play(BeepPattern::MODE_ARMED);
  }

  applyIndicators();
}

void SensorAlarmLogic::enterBypass(BeepPattern pattern) {
  unsigned long now = millis();

  if (_mode == SensorMode::BYPASS && (long)(_bypassUntilMs - now) > 0) {
    _bypassUntilMs += BYPASS_INCREMENT_MS;
  } else {
    _bypassUntilMs = now + BYPASS_INCREMENT_MS;
  }

  _beeper.stop();
  setMode(SensorMode::BYPASS);
  _beeper.play(pattern);
  applyIndicators();
  markStateChanged();
}

void SensorAlarmLogic::enterAlarm() {
  if (_mode == SensorMode::ALARM) {
    return;
  }

  setMode(SensorMode::ALARM);
  _beeper.play(BeepPattern::ALERT);
  applyIndicators();
  markStateChanged();
}

void SensorAlarmLogic::handleButtonEvents() {
  if (_bypassButton.wasPressed()) {
    enterBypass(BeepPattern::MODE_BYPASS);
  }
}

void SensorAlarmLogic::handleDoorEvents() {
  if (_doorInput.rose()) {
    markStateChanged();

    if (_mode == SensorMode::BYPASS) {
      return;
    }

    enterAlarm();
    return;
  }

  if (_doorInput.fell()) {
    markStateChanged();

    if (_mode == SensorMode::ALARM) {
      _beeper.stop();
      enterArmed(false);
      _beeper.play(BeepPattern::DOOR_CLOSE);
    }
  }
}

void SensorAlarmLogic::updateBypassTimeout() {
  if (_mode != SensorMode::BYPASS) {
    return;
  }

  unsigned long now = millis();

  if ((long)(now - _bypassUntilMs) >= 0) {
    enterArmed(false);
  }
}

void SensorAlarmLogic::updateBatteryState() {
  unsigned long now = millis();
  BatteryState newState = toSharedBatteryState(_battery.readState());

  if (newState != _batteryState) {
    _batteryState = newState;
    applyIndicators();
    markStateChanged();

    if ((_batteryState == BatteryState::LOW_BATTERY ||
         _batteryState == BatteryState::CRITICAL) &&
        _mode != SensorMode::ALARM &&
        _mode != SensorMode::BYPASS) {
      _beeper.play(BeepPattern::BATTERY_LOW);
      _lastBatteryReminderMs = now;
    }
  }

  if (_batteryState == BatteryState::LOW_BATTERY ||
      _batteryState == BatteryState::CRITICAL) {
    unsigned long reminderInterval =
      (_batteryState == BatteryState::CRITICAL)
        ? BATTERY_CRITICAL_BEEP_REMINDER_MS
        : BATTERY_LOW_BEEP_REMINDER_MS;

    if ((now - _lastBatteryReminderMs) >= reminderInterval) {
      if (_mode != SensorMode::ALARM && _mode != SensorMode::BYPASS) {
        _beeper.play(BeepPattern::BATTERY_LOW);
      }
      _lastBatteryReminderMs = now;
    }
  }
}

void SensorAlarmLogic::requestSetModeArmed() {
  enterArmed(true);
}

void SensorAlarmLogic::requestSetModeBypass() {
  enterBypass(BeepPattern::BYPASS_CONFIRM_LONG);
}

void SensorAlarmLogic::requestClearAlarm() {
  _beeper.stop();

  if (_doorInput.isPressed()) {
    enterAlarm();
    return;
  }

  enterArmed(true);
}