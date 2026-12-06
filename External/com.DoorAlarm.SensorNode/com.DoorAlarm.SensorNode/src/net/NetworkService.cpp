#include "NetworkService.h"

static const char* PREF_NAMESPACE = "wifi";
static const char* PREF_KEY_SSID = "ssid";
static const char* PREF_KEY_PASS = "pass";
static const unsigned long WIFI_CONNECT_TIMEOUT_MS = 15000;

NetworkService::NetworkService(IStatusSource& statusSource, AlarmController& alarmController)
  : _webPortal(statusSource, alarmController), _statusSource(statusSource), _alarmController(alarmController) {
}

void NetworkService::begin() {
  loadCredentials();

  bool connected = connectToSavedWifi();

  if (!connected) {
    startAccessPoint();
  }

  applyPortalState();
  _webPortal.begin();
}

void NetworkService::update() {
  _webPortal.update();
  processPendingCredentials();
}

void NetworkService::loadCredentials() {
  _preferences.begin(PREF_NAMESPACE, true);
  _savedSsid = _preferences.getString(PREF_KEY_SSID, "");
  _savedPassword = _preferences.getString(PREF_KEY_PASS, "");
  _preferences.end();

  if (_savedSsid.length() > 0) {
    Serial.print("Loaded saved Wi-Fi SSID: ");
    Serial.println(_savedSsid);
  } else {
    Serial.println("No saved Wi-Fi credentials found");
  }
}

void NetworkService::saveCredentials(const String& ssid, const String& password) {
  _preferences.begin(PREF_NAMESPACE, false);
  _preferences.putString(PREF_KEY_SSID, ssid);
  _preferences.putString(PREF_KEY_PASS, password);
  _preferences.end();

  _savedSsid = ssid;
  _savedPassword = password;

  Serial.print("Saved Wi-Fi credentials for SSID: ");
  Serial.println(_savedSsid);
}

bool NetworkService::connectToSavedWifi() {
  if (_savedSsid.isEmpty()) {
    return false;
  }

  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(_savedSsid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(_savedSsid.c_str(), _savedPassword.c_str());

  unsigned long startedMs = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startedMs) < WIFI_CONNECT_TIMEOUT_MS) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    _apMode = false;

    Serial.println("Wi-Fi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    return true;
  }

  Serial.println("Wi-Fi connect failed");
  return false;
}

void NetworkService::startAccessPoint() {
  Serial.println("Starting access point");

  WiFi.disconnect(true, true);
  delay(100);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(_apSsid.c_str());

  _apMode = true;

  Serial.print("AP SSID: ");
  Serial.println(_apSsid);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
}

void NetworkService::applyPortalState() {
  _webPortal.setApMode(_apMode);

  if (_apMode) {
    _webPortal.setNetworkLabel(_apSsid);
  } else {
    _webPortal.setNetworkLabel(_savedSsid);
  }
}

void NetworkService::processPendingCredentials() {
  if (!_webPortal.hasPendingCredentials()) {
    return;
  }

  String ssid = _webPortal.pendingSsid();
  String password = _webPortal.pendingPassword();
  _webPortal.clearPendingCredentials();

  Serial.print("Received new Wi-Fi credentials for SSID: ");
  Serial.println(ssid);

  saveCredentials(ssid, password);

  WiFi.disconnect(true, true);
  delay(500);

  bool connected = connectToSavedWifi();

  if (!connected) {
    startAccessPoint();
  }

  applyPortalState();
}