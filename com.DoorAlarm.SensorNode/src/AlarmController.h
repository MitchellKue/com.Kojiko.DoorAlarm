#pragma once
#include <Arduino.h>
#include "Types.h"
#include "DoorSensor.h"
#include "Button.h"
#include "Beeper.h"
#include "ILightEngine.h"
#include "BatterySensor.h"
#include "net/IStatusSource.h"

class AlarmController : public IStatusSource {
public:
  AlarmController(DoorSensor& door, Button& bypassButton, Beeper& beeper, ILightEngine& light, BatterySensor& battery);

  void begin();
  void update();

  DeviceMode currentMode() const override;
  bool isDoorOpen() const override;
  float batteryVoltage() const override;

  void enterBypass(BeepPattern pattern);
  void requestBypassFromButton();
  void requestBypassFromWeb();

private:
  DoorSensor& _door;
  Button& _button;
  Beeper& _beeper;
  ILightEngine& _light;
  BatterySensor& _battery;

  DeviceMode _mode = DeviceMode::ARMED;
  unsigned long _bypassUntilMs = 0;

  BatteryState _batteryState = BatteryState::NORMAL;
  unsigned long _lastBatteryReminderMs = 0;

  void runStartupTest();
  void setMode(DeviceMode mode);

  void enterArmed(bool playTone);
  void enterBypass();
  void enterAlarm();

  void handleDoorEvents();
  void handleButtonEvents();
  void updateBypassTimeout();
  void updateBatteryMonitoring();

  void applyIndicatorsForMode();
  const char* modeToString(DeviceMode mode);
};