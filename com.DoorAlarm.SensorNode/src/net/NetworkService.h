#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>
#include "IStatusSource.h"
#include "WebPortal.h"
#include "../AlarmController.h"

class NetworkService {
public:
  NetworkService(IStatusSource& statusSource, AlarmController& alarmController);

  void begin();
  void update();

private:
  Preferences _preferences;
  WebPortal _webPortal;
  IStatusSource& _statusSource;
  AlarmController& _alarmController;

  bool _apMode = false;
  String _apSsid = "DoorAlarm-Setup";
  String _savedSsid;
  String _savedPassword;
  unsigned long _lastConnectAttemptMs = 0;

  void loadCredentials();
  void saveCredentials(const String& ssid, const String& password);
  bool connectToSavedWifi();
  void startAccessPoint();
  void applyPortalState();
  void processPendingCredentials();
};