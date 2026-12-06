#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <RadioProtocol.h>

// ============================================================
// SensorRadioEspNow
// ------------------------------------------------------------
// Handles ESP-NOW transport for a sensor node.
//
// Reliability rule:
// Sensor and base must share the same fixed radio channel.
// This class initializes ESP-NOW using that shared channel
// contract and receives command packets from the base.
// ============================================================
class SensorRadioEspNow {
public:
  bool begin(const uint8_t baseMac[6]);

  bool sendStatusPacket(const RadioPacket& packet);

  bool hasPendingCommand() const;
  bool popPendingCommand(RadioPacket& outPacket);

  void printLocalMac() const;

private:
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  static void onDataRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len);
#else
  static void onDataRecv(const uint8_t* macAddr, const uint8_t* data, int len);
#endif

  static void onDataSent(const uint8_t* macAddr, esp_now_send_status_t status);

  uint8_t _baseMac[6] = {0, 0, 0, 0, 0, 0};

  static volatile bool _hasPendingCommand;
  static RadioPacket _pendingCommand;
};