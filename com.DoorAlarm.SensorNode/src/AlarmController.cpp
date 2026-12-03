#include "AlarmController.h"
#include "Config.h"

static const RgbColor COLOR_GREEN  = {0, 180, 0};
static const RgbColor COLOR_AMBER  = {255, 100, 0};
static const RgbColor COLOR_RED    = {255, 0, 0};
static const RgbColor COLOR_BLUE   = {0, 0, 255};
static const RgbColor COLOR_PURPLE = {160, 0, 200};

AlarmController::AlarmController(DoorSensor& door, Button& bypassButton, Beeper& beeper, ILightEngine& light, BatterySensor& battery)
  : _door(door), _button(bypassButton), _beeper(beeper), _light(light), _battery(battery) {
}

DeviceMode AlarmController::currentMode() const {
  return _mode;
}

bool AlarmController::isDoorOpen() const {
  return _door.isOpen();
}

float AlarmController::batteryVoltage() const {
  return _battery.readVoltage();
}

const char* AlarmController::modeToString(DeviceMode mode) {
  switch (mode) {
    case DeviceMode::ARMED:  return "ARMED";
    case DeviceMode::BYPASS: return "BYPASS";
    case DeviceMode::ALARM:  return "ALARM";
    default: return "?";
  }
}

void AlarmController::runStartupTest() {
  Serial.println("Startup test begin");

  _light.setSolid(COLOR_BLUE);
  _beeper.play(BeepPattern::TEST);
  delay(STARTUP_TEST_STEP_MS);

  _light.setSolid(COLOR_RED);
  delay(STARTUP_TEST_STEP_MS);

  _light.setSolid(COLOR_GREEN);
  delay(STARTUP_TEST_STEP_MS);

  _beeper.play(BeepPattern::BOOT);
  delay(STARTUP_TEST_STEP_MS);

  _light.off();
  _beeper.stop();

  Serial.println("Startup test complete");
}

void AlarmController::begin() {
  _door.begin();
  _button.begin();
  _beeper.begin();
  _light.begin();
  _battery.begin();

  runStartupTest();

  _batteryState = _battery.readState();
  _lastBatteryReminderMs = millis();

  if (_door.isOpen()) {
    Serial.println("Boot with door open -> alarm");
    enterAlarm();
  } else {
    enterArmed(false);
  }
}

void AlarmController::setMode(DeviceMode mode) {
  if (_mode == mode) {
    return;
  }

  _mode = mode;

  Serial.print("Mode -> ");
  Serial.println(modeToString(_mode));

  applyIndicatorsForMode();
}

void AlarmController::applyIndicatorsForMode() {
  if (_mode == DeviceMode::ALARM) {
    _light.setBlink(COLOR_RED, LIGHT_BLINK_ALERT_MS);
    return;
  }

  if (_mode == DeviceMode::BYPASS) {
    _light.setBlink(COLOR_PURPLE, LIGHT_BLINK_BYPASS_MS);
    return;
  }

  if (_batteryState == BatteryState::LOW_BATTERY || _batteryState == BatteryState::CRITICAL) {
    _light.setBreathe(COLOR_AMBER, LIGHT_BREATHE_LOW_BATTERY_MS);
    return;
  }

  _light.setSolid(COLOR_GREEN);
}

void AlarmController::enterArmed(bool playTone) {
  _beeper.stop();

  if (_door.isOpen()) {
    Serial.println("Cannot remain armed: door is open");
    enterAlarm();
    return;
  }

  setMode(DeviceMode::ARMED);

  if (playTone) {
    _beeper.play(BeepPattern::MODE_ARMED);
  }

  applyIndicatorsForMode();
}

void AlarmController::enterBypass(BeepPattern pattern) {
  unsigned long now = millis();

  _beeper.stop();

  if (_mode == DeviceMode::BYPASS && (long)(_bypassUntilMs - now) > 0) {
    _bypassUntilMs += BYPASS_INCREMENT_MS;
  } else {
    _bypassUntilMs = now + BYPASS_INCREMENT_MS;
  }

  setMode(DeviceMode::BYPASS);
  _beeper.play(pattern);

  Serial.print("Bypass until ms=");
  Serial.println(_bypassUntilMs);

  applyIndicatorsForMode();
}

void AlarmController::requestBypassFromButton() {
  enterBypass(BeepPattern::MODE_BYPASS);
}

void AlarmController::requestBypassFromWeb() {
  enterBypass(BeepPattern::BYPASS_CONFIRM_LONG);
}

void AlarmController::enterAlarm() {
  if (_mode == DeviceMode::ALARM) {
    return;
  }

  setMode(DeviceMode::ALARM);
  _beeper.play(BeepPattern::ALERT);
  Serial.println("Alarm triggered");
}

void AlarmController::handleButtonEvents() {
  if (_button.wasPressed()) {
    Serial.println("Bypass button pressed");
    requestBypassFromButton();
  }
}

void AlarmController::handleDoorEvents() {
  if (_door.roseOpen()) {
    Serial.println("Door opened");

    if (_mode == DeviceMode::BYPASS) {
      return;
    }

    enterAlarm();
    return;
  }

  if (_door.fellClosed()) {
    Serial.println("Door closed");

    if (_mode == DeviceMode::ALARM) {
      _beeper.stop();
      enterArmed(false);
      _beeper.play(BeepPattern::DOOR_CLOSE);
    }
  }
}

void AlarmController::updateBypassTimeout() {
  if (_mode != DeviceMode::BYPASS) {
    return;
  }

  unsigned long now = millis();

  if ((long)(now - _bypassUntilMs) >= 0) {
    Serial.println("Bypass expired");
    enterArmed(false);
  }
}

void AlarmController::updateBatteryMonitoring() {
  BatteryState newState = _battery.readState();
  unsigned long now = millis();

  if (newState != _batteryState) {
    _batteryState = newState;

    Serial.print("Battery state -> ");
    switch (_batteryState) {
      case BatteryState::HEALTHY:
        Serial.println("HEALTHY");
        break;
      case BatteryState::NORMAL:
        Serial.println("NORMAL");
        break;
      case BatteryState::LOW_BATTERY:
        Serial.println("LOW_BATTERY");
        break;
      case BatteryState::CRITICAL:
        Serial.println("CRITICAL");
        break;
    }

    applyIndicatorsForMode();

    if (_batteryState == BatteryState::LOW_BATTERY || _batteryState == BatteryState::CRITICAL) {
      if (_mode != DeviceMode::ALARM && _mode != DeviceMode::BYPASS) {
        _beeper.play(BeepPattern::BATTERY_LOW);
      }
      _lastBatteryReminderMs = now;
    }
  }

  if (_batteryState == BatteryState::LOW_BATTERY || _batteryState == BatteryState::CRITICAL) {
    unsigned long reminderInterval =
      (_batteryState == BatteryState::CRITICAL)
        ? BATTERY_CRITICAL_BEEP_REMINDER_MS
        : BATTERY_LOW_BEEP_REMINDER_MS;

    if ((now - _lastBatteryReminderMs) >= reminderInterval) {
      if (_mode != DeviceMode::ALARM && _mode != DeviceMode::BYPASS) {
        _beeper.play(BeepPattern::BATTERY_LOW);
      }
      _lastBatteryReminderMs = now;
    }
  }
}

void AlarmController::update() {
  _door.update();
  _button.update();

  handleButtonEvents();
  handleDoorEvents();
  updateBypassTimeout();
  updateBatteryMonitoring();

  _beeper.update();
  _light.update();
}