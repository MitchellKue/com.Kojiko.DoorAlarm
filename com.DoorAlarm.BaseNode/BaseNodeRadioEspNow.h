#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <RadioProtocol.h>

// ============================================================
// BaseNodeRadioEspNow
// ------------------------------------------------------------
// Handles ESP-NOW transport for the base station.
//
// Important design rule:
// This class no longer decides Wi-Fi mode/channel.
// Wi-Fi setup must happen first, and ESP-NOW is then started
// on the already-established fixed channel.
// ============================================================
class BaseNodeRadioEspNow {
public:
  bool begin();

  bool hasPendingPacket() const;
  bool popPendingPacket(RadioPacket& outPacket, uint8_t outMac[6]);

  bool addPeer(const uint8_t peerMac[6]);
  bool sendPacket(const uint8_t peerMac[6], const RadioPacket& packet);

  void printLocalMac() const;

private:
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  static void onDataRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len);
#else
  static void onDataRecv(const uint8_t* macAddr, const uint8_t* data, int len);
#endif

  static void onDataSent(const uint8_t* macAddr, esp_now_send_status_t status);

  static volatile bool _hasPendingPacket;
  static RadioPacket _pendingPacket;
  static uint8_t _pendingSenderMac[6];
};