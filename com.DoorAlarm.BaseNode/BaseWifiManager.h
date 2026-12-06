#pragma once

#include <Arduino.h>

// ============================================================
// BaseWifiManager
// ------------------------------------------------------------
// Manages Wi-Fi startup for the base station.
//
// Reliability rule:
// ESP-NOW is authoritative, so Wi-Fi must not move the radio
// away from the system's fixed channel.
//
// Behavior:
// - if saved credentials exist and target AP is on the fixed
//   channel, connect in STA mode
// - otherwise start setup AP on the fixed channel
// ============================================================
class BaseWifiManager {
public:
  BaseWifiManager();

  // Boot Wi-Fi system:
  // - try stored credentials if channel-compatible
  // - otherwise start setup AP on fixed radio channel
  void begin();

  // True when running setup AP
  bool isApMode() const;

  // True when STA is connected
  bool isConnected() const;

  // SSID if connected, or AP name if in setup mode
  String networkLabel() const;

  // Human-readable IP string
  String ipAddressString() const;

  // Credential management
  bool hasStoredCredentials() const;
  bool saveCredentials(const String& ssid, const String& password);
  void clearCredentials();

private:
  bool loadCredentials(String& ssid, String& password);

  // Attempt STA connection after compatibility check
  bool connectToStation(const String& ssid, const String& password);

  // Verify target SSID is on the same channel as ESP-NOW
  bool isStationChannelCompatible(const String& ssid);

  // Start local setup/config AP on the fixed channel
  void startAccessPoint();

private:
  bool _apMode = false;
  String _networkLabel;
};