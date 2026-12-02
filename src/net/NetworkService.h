#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>
#include "IStatusSource.h"
#include "WebPortal.h"

class NetworkService {
public:
  explicit NetworkService(IStatusSource& statusSource);

  void begin();
  void update();

private:
  Preferences _preferences;
  WebPortal _webPortal;
  IStatusSource& _statusSource;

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