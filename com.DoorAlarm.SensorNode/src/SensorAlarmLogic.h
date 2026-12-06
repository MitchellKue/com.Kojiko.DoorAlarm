#pragma once

#include <Arduino.h>
#include <Beeper.h>
#include <CommonTypes.h>
#include <IStatusSource.h>

class Button;
class BatterySensor;
class LightEngine;

class SensorAlarmLogic : public IStatusSource {
public:
  SensorAlarmLogic(
    Button& doorInput,
    Button& bypassButton,
    Beeper& beeper,
    LightEngine& light,
    BatterySensor& battery
  );

  void begin();
  void update();

  SensorMode currentMode() const override;
  bool isDoorOpen() const override;
  float batteryVoltage() const override;
  BatteryState currentBatteryState() const override;

  bool consumeStateChanged();

  void requestSetModeArmed();
  void requestSetModeBypass();
  void requestClearAlarm();

private:
  void markStateChanged();
  void setMode(SensorMode mode);
  void applyIndicators();

  void enterArmed(bool playTone);
  void enterBypass(BeepPattern pattern);
  void enterAlarm();

  void handleButtonEvents();
  void handleDoorEvents();
  void updateBypassTimeout();
  void updateBatteryState();

  Button& _doorInput;
  Button& _bypassButton;
  Beeper& _beeper;
  LightEngine& _light;
  BatterySensor& _battery;

  SensorMode _mode = SensorMode::UNKNOWN;
  BatteryState _batteryState = BatteryState::UNKNOWN;

  unsigned long _bypassUntilMs = 0;
  unsigned long _lastBatteryReminderMs = 0;
  bool _stateChanged = false;
};