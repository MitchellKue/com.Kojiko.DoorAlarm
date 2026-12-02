#include "AlarmController.h"
#include "Config.h"

static const RgbColor COLOR_GREEN = {0, 180, 0};
static const RgbColor COLOR_AMBER = {255, 100, 0};
static const RgbColor COLOR_RED   = {255, 0, 0};
static const RgbColor COLOR_BLUE  = {0, 0, 255};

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
  enterArmed(false);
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
  switch (_mode) {
    case DeviceMode::ARMED:
      _light.setSolid(COLOR_GREEN);
      break;

    case DeviceMode::BYPASS:
      _light.setBlink(COLOR_AMBER, LIGHT_BLINK_BYPASS_MS);
      break;

    case DeviceMode::ALARM:
      _light.setBlink(COLOR_RED, LIGHT_BLINK_ALERT_MS);
      break;
  }
}

void AlarmController::enterArmed(bool playTone) {
  _beeper.stop();
  setMode(DeviceMode::ARMED);

  if (playTone) {
    _beeper.play(BeepPattern::MODE_ARMED);
  }
}

void AlarmController::enterBypass() {
  unsigned long now = millis();

  _beeper.stop();

  if (_mode == DeviceMode::BYPASS && (long)(_bypassUntilMs - now) > 0) {
    _bypassUntilMs += BYPASS_INCREMENT_MS;
  } else {
    _bypassUntilMs = now + BYPASS_INCREMENT_MS;
  }

  setMode(DeviceMode::BYPASS);
  _beeper.play(BeepPattern::MODE_BYPASS);

  Serial.print("Bypass until ms=");
  Serial.println(_bypassUntilMs);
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
    enterBypass();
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

    if (_door.isOpen()) {
      enterAlarm();
    }
  }
}

void AlarmController::update() {
  _door.update();
  _button.update();

  handleButtonEvents();
  handleDoorEvents();
  updateBypassTimeout();

  _beeper.update();
  _light.update();
}