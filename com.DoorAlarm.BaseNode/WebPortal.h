#pragma once
#include <Arduino.h>
#include <WebServer.h>
#include "IStatusSource.h"
#include "src/BaseNodeLogic.h"
#include "BaseNodeRadioEspNow.h"

class WebPortal {
public:
  WebPortal(BaseNodeLogic& baseLogic, BaseNodeRadioEspNow& radio, uint32_t& sequenceNumber);

  void begin();
  void update();

  void setApMode(bool apMode);
  void setNetworkLabel(const String& label);

  bool hasPendingCredentials() const;
  String pendingSsid() const;
  String pendingPassword() const;
  void clearPendingCredentials();

private:
  WebServer _server;
  BaseNodeLogic& _baseLogic;
  BaseNodeRadioEspNow& _radio;
  uint32_t& _sequenceNumber;

  bool _apMode = false;
  String _networkLabel;
  bool _hasPendingCredentials = false;
  String _pendingSsid;
  String _pendingPassword;

  void registerRoutes();

  void handleRoot();
  void handleStatus();
  void handleConfigure();
  void handleBypass();
  void handleNotFound();

  String htmlPage() const;
  String statusJson() const;

  const char* modeToApiString(SensorMode mode) const;
  const char* doorToApiString(bool open) const;
};