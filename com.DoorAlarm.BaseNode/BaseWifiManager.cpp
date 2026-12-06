#include "BaseWifiManager.h"

#include <WiFi.h>
#include <Preferences.h>
#include "DoorAlarmRadioConfig.h"

namespace {
  static const char* PREF_NAMESPACE = "wifi";
  static const char* PREF_KEY_SSID = "ssid";
  static const char* PREF_KEY_PASS = "pass";

  static const char* SETUP_AP_SSID = "DoorAlarm-Setup";
  static const char* SETUP_AP_PASSWORD = "";
  static const unsigned long CONNECT_TIMEOUT_MS = 15000;
}

BaseWifiManager::BaseWifiManager() {
}

// ============================================================
// begin()
// ------------------------------------------------------------
// Startup policy:
// 1. Load stored credentials
// 2. If credentials exist, scan for that SSID and verify
//    its channel matches the fixed DoorAlarm channel
// 3. If compatible, connect in STA mode
// 4. Otherwise fall back to setup AP mode
//
// This protects ESP-NOW from being broken by Wi-Fi joining
// a network on the wrong channel.
// ============================================================
void BaseWifiManager::begin() {
  Serial.print("DoorAlarm fixed radio channel: ");
  Serial.println(DOORALARM_RADIO_CHANNEL);

  String ssid;
  String password;

  if (loadCredentials(ssid, password)) {
    Serial.print("Stored Wi-Fi found. Checking channel for SSID: ");
    Serial.println(ssid);

    if (isStationChannelCompatible(ssid)) {
      Serial.print("SSID channel is compatible. Connecting to: ");
      Serial.println(ssid);

      if (connectToStation(ssid, password)) {
        _apMode = false;
        _networkLabel = WiFi.SSID();

        Serial.println("Wi-Fi connected.");
        Serial.print("Connected channel: ");
        Serial.println(WiFi.channel());
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());
        return;
      }

      Serial.println("Stored Wi-Fi connect failed. Starting AP setup.");
    } else {
      Serial.println("Stored Wi-Fi channel incompatible with fixed ESP-NOW channel.");
      Serial.println("Starting AP setup instead.");
    }
  } else {
    Serial.println("No stored Wi-Fi credentials. Starting AP setup.");
  }

  startAccessPoint();
}

bool BaseWifiManager::isApMode() const {
  return _apMode;
}

bool BaseWifiManager::isConnected() const {
  return (!_apMode && WiFi.status() == WL_CONNECTED);
}

String BaseWifiManager::networkLabel() const {
  return _networkLabel;
}

String BaseWifiManager::ipAddressString() const {
  if (_apMode) {
    return WiFi.softAPIP().toString();
  }

  if (WiFi.status() == WL_CONNECTED) {
    return WiFi.localIP().toString();
  }

  return String("");
}

bool BaseWifiManager::hasStoredCredentials() const {
  Preferences prefs;
  prefs.begin(PREF_NAMESPACE, true);
  String ssid = prefs.getString(PREF_KEY_SSID, "");
  prefs.end();
  return ssid.length() > 0;
}

// ============================================================
// saveCredentials()
// ------------------------------------------------------------
// Saves Wi-Fi credentials for later boot attempts.
//
// Note:
// Saving credentials does not guarantee they will be used.
// On boot, the network must still pass the fixed-channel
// compatibility check.
// ============================================================
bool BaseWifiManager::saveCredentials(const String& ssid, const String& password) {
  if (ssid.length() == 0) {
    return false;
  }

  Preferences prefs;
  if (!prefs.begin(PREF_NAMESPACE, false)) {
    return false;
  }

  prefs.putString(PREF_KEY_SSID, ssid);
  prefs.putString(PREF_KEY_PASS, password);
  prefs.end();

  Serial.print("Saved Wi-Fi credentials for SSID: ");
  Serial.println(ssid);

  return true;
}

void BaseWifiManager::clearCredentials() {
  Preferences prefs;
  if (prefs.begin(PREF_NAMESPACE, false)) {
    prefs.remove(PREF_KEY_SSID);
    prefs.remove(PREF_KEY_PASS);
    prefs.end();
  }
}

bool BaseWifiManager::loadCredentials(String& ssid, String& password) {
  Preferences prefs;
  if (!prefs.begin(PREF_NAMESPACE, true)) {
    return false;
  }

  ssid = prefs.getString(PREF_KEY_SSID, "");
  password = prefs.getString(PREF_KEY_PASS, "");
  prefs.end();

  return ssid.length() > 0;
}

// ============================================================
// isStationChannelCompatible()
// ------------------------------------------------------------
// Scan for the saved SSID and compare its Wi-Fi channel to
// the DoorAlarm fixed radio channel.
//
// Returns true only if:
// - the SSID is found
// - its channel matches DOORALARM_RADIO_CHANNEL
//
// If not, STA mode is rejected to protect ESP-NOW.
// ============================================================
bool BaseWifiManager::isStationChannelCompatible(const String& ssid) {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(200);

  Serial.println("Scanning Wi-Fi networks for channel check...");
  int networkCount = WiFi.scanNetworks(false, true);

  if (networkCount <= 0) {
    Serial.println("No Wi-Fi networks found during scan.");
    return false;
  }

  for (int i = 0; i < networkCount; ++i) {
    String foundSsid = WiFi.SSID(i);
    if (foundSsid == ssid) {
      int foundChannel = WiFi.channel(i);

      Serial.print("Found target SSID on channel: ");
      Serial.println(foundChannel);

      return foundChannel == DOORALARM_RADIO_CHANNEL;
    }
  }

  Serial.println("Stored SSID not found during scan.");
  return false;
}

// ============================================================
// connectToStation()
// ------------------------------------------------------------
// Connect to the saved Wi-Fi network in STA mode.
//
// Even after pre-checking, we still verify the connected
// channel again once the connection completes. This guards
// against unexpected mismatch or AP changes.
// ============================================================
bool BaseWifiManager::connectToStation(const String& ssid, const String& password) {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(200);

  WiFi.begin(ssid.c_str(), password.c_str());

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - start) < CONNECT_TIMEOUT_MS) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  if (WiFi.channel() != DOORALARM_RADIO_CHANNEL) {
    Serial.print("Connected, but channel mismatch detected. Actual channel: ");
    Serial.println(WiFi.channel());
    WiFi.disconnect(true, true);
    delay(200);
    return false;
  }

  return true;
}

// ============================================================
// startAccessPoint()
// ------------------------------------------------------------
// Start the setup/config AP on the same fixed channel used
// by ESP-NOW.
//
// This is essential. If the AP were allowed to choose a
// different/default channel, ESP-NOW reliability could break.
// ============================================================
void BaseWifiManager::startAccessPoint() {
  WiFi.mode(WIFI_AP);
  bool started = WiFi.softAP(
    SETUP_AP_SSID,
    SETUP_AP_PASSWORD,
    DOORALARM_RADIO_CHANNEL
  );

  _apMode = true;
  _networkLabel = SETUP_AP_SSID;

  if (!started) {
    Serial.println("Failed to start setup AP.");
    return;
  }

  Serial.println("Setup AP started.");
  Serial.print("AP channel: ");
  Serial.println(DOORALARM_RADIO_CHANNEL);
  Serial.print("AP SSID: ");
  Serial.println(SETUP_AP_SSID);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
}