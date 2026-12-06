#include "BaseNodeRadioEspNow.h"
#include "DoorAlarmRadioConfig.h"
#include <esp_wifi.h>

volatile bool BaseNodeRadioEspNow::_hasPendingPacket = false;
RadioPacket BaseNodeRadioEspNow::_pendingPacket = {};
uint8_t BaseNodeRadioEspNow::_pendingSenderMac[6] = {0, 0, 0, 0, 0, 0};

// ============================================================
// begin()
// ------------------------------------------------------------
// Initialize ESP-NOW transport for base-only radio use.
//
// In the current simplified configuration, the base is not
// using the Wi-Fi manager, so this function must ensure the
// Wi-Fi radio is placed into STA mode and aligned to the fixed
// DoorAlarm channel before ESP-NOW starts.
// ============================================================
bool BaseNodeRadioEspNow::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(200);

#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  bool channelSet = WiFi.setChannel(DOORALARM_RADIO_CHANNEL);
  if (!channelSet) {
    Serial.println("Failed to set Wi-Fi channel");
  }
#else
  esp_err_t channelResult = esp_wifi_set_channel(DOORALARM_RADIO_CHANNEL, WIFI_SECOND_CHAN_NONE);
  if (channelResult != ESP_OK) {
    Serial.print("esp_wifi_set_channel failed: ");
    Serial.println(channelResult);
  }
#endif

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return false;
  }

  if (esp_now_register_recv_cb(onDataRecv) != ESP_OK) {
    Serial.println("ESP-NOW receive callback registration failed");
    return false;
  }

  if (esp_now_register_send_cb(onDataSent) != ESP_OK) {
    Serial.println("ESP-NOW send callback registration failed");
    return false;
  }

  Serial.println("ESP-NOW initialized");
  Serial.print("Fixed radio channel: ");
  Serial.println(DOORALARM_RADIO_CHANNEL);
  Serial.print("Current Wi-Fi channel: ");
  Serial.println(WiFi.channel());
  Serial.print("RadioPacket size: ");
  Serial.println(sizeof(RadioPacket));
  printLocalMac();

  return true;
}

bool BaseNodeRadioEspNow::hasPendingPacket() const {
  return _hasPendingPacket;
}

bool BaseNodeRadioEspNow::popPendingPacket(RadioPacket& outPacket, uint8_t outMac[6]) {
  if (!_hasPendingPacket) {
    return false;
  }

  outPacket = _pendingPacket;
  memcpy(outMac, _pendingSenderMac, 6);
  _hasPendingPacket = false;
  return true;
}

bool BaseNodeRadioEspNow::addPeer(const uint8_t peerMac[6]) {
  esp_now_peer_info_t peerInfo{};
  memcpy(peerInfo.peer_addr, peerMac, 6);
  peerInfo.channel = DOORALARM_RADIO_CHANNEL;
  peerInfo.encrypt = false;

  esp_err_t result = esp_now_add_peer(&peerInfo);

  if (result == ESP_OK || result == ESP_ERR_ESPNOW_EXIST) {
    return true;
  }

  Serial.print("esp_now_add_peer failed: ");
  Serial.println(result);
  return false;
}

bool BaseNodeRadioEspNow::sendPacket(const uint8_t peerMac[6], const RadioPacket& packet) {
  esp_err_t result = esp_now_send(
    peerMac,
    reinterpret_cast<const uint8_t*>(&packet),
    sizeof(packet)
  );

  if (result != ESP_OK) {
    Serial.print("esp_now_send failed: ");
    Serial.println(result);
    return false;
  }

  return true;
}

void BaseNodeRadioEspNow::printLocalMac() const {
  Serial.print("Base MAC: ");
  Serial.println(WiFi.macAddress());
}

#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
void BaseNodeRadioEspNow::onDataRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  if (info == nullptr || info->src_addr == nullptr) {
    return;
  }
  memcpy(_pendingSenderMac, info->src_addr, 6);
#else
void BaseNodeRadioEspNow::onDataRecv(const uint8_t* macAddr, const uint8_t* data, int len) {
  if (macAddr == nullptr) {
    return;
  }
  memcpy(_pendingSenderMac, macAddr, 6);
#endif

  if (len != sizeof(RadioPacket)) {
    return;
  }

  memcpy((void*)&_pendingPacket, data, sizeof(RadioPacket));
  _hasPendingPacket = true;
}

void BaseNodeRadioEspNow::onDataSent(const uint8_t* macAddr, esp_now_send_status_t status) {
  (void)macAddr;

  Serial.print("ESP-NOW send status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "SUCCESS" : "FAIL");
}