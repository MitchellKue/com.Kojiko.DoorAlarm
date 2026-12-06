#include "SensorRadioEspNow.h"
#include "DoorAlarmRadioConfig.h"

volatile bool SensorRadioEspNow::_hasPendingCommand = false;
RadioPacket SensorRadioEspNow::_pendingCommand = {};

// ============================================================
// begin()
// ------------------------------------------------------------
// Initialize sensor-side ESP-NOW transport.
//
// Startup policy:
// - configure Wi-Fi radio into STA mode
// - ensure radio is on the shared DoorAlarm channel
// - initialize ESP-NOW
// - register base as a peer on the same fixed channel
//
// This keeps the sensor aligned with the base station and
// prevents Wi-Fi defaults from drifting to another channel.
// ============================================================
bool SensorRadioEspNow::begin(const uint8_t baseMac[6]) {
  memcpy(_baseMac, baseMac, 6);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(200);

#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  bool channelSet = WiFi.setChannel(DOORALARM_RADIO_CHANNEL);
  if (!channelSet) {
    Serial.println("Failed to set Wi-Fi channel for sensor");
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

  esp_now_peer_info_t peerInfo{};
  memcpy(peerInfo.peer_addr, _baseMac, 6);
  peerInfo.channel = DOORALARM_RADIO_CHANNEL;
  peerInfo.encrypt = false;

  esp_err_t peerResult = esp_now_add_peer(&peerInfo);
  if (peerResult != ESP_OK && peerResult != ESP_ERR_ESPNOW_EXIST) {
    Serial.print("esp_now_add_peer failed: ");
    Serial.println(peerResult);
    return false;
  }

  Serial.println("ESP-NOW initialized");
  Serial.print("Fixed radio channel: ");
  Serial.println(DOORALARM_RADIO_CHANNEL);
  Serial.print("Current Wi-Fi channel: ");
  Serial.println(WiFi.channel());
  Serial.print("Sensor MAC: ");
  Serial.println(WiFi.macAddress());
  Serial.print("RadioPacket size: ");
  Serial.println(sizeof(RadioPacket));

  return true;
}

// ============================================================
// sendStatusPacket()
// ------------------------------------------------------------
// Send a sensor status packet to the base station.
//
// The base must already be registered as a peer on the shared
// fixed radio channel.
// ============================================================
bool SensorRadioEspNow::sendStatusPacket(const RadioPacket& packet) {
  esp_err_t result = esp_now_send(
    _baseMac,
    reinterpret_cast<const uint8_t*>(&packet),
    sizeof(RadioPacket)
  );

  if (result != ESP_OK) {
    Serial.print("esp_now_send failed: ");
    Serial.println(result);
    return false;
  }

  return true;
}

bool SensorRadioEspNow::hasPendingCommand() const {
  return _hasPendingCommand;
}

bool SensorRadioEspNow::popPendingCommand(RadioPacket& outPacket) {
  if (!_hasPendingCommand) {
    return false;
  }

  outPacket = _pendingCommand;
  _hasPendingCommand = false;
  return true;
}

void SensorRadioEspNow::printLocalMac() const {
  Serial.print("Sensor MAC: ");
  Serial.println(WiFi.macAddress());
}

#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
void SensorRadioEspNow::onDataRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  (void)info;
#else
void SensorRadioEspNow::onDataRecv(const uint8_t* macAddr, const uint8_t* data, int len) {
  (void)macAddr;
#endif
  if (len != sizeof(RadioPacket)) {
    return;
  }

  RadioPacket packet{};
  memcpy(&packet, data, sizeof(RadioPacket));

  if (packet.packetType != PacketType::COMMAND) {
    return;
  }

  _pendingCommand = packet;
  _hasPendingCommand = true;
}

void SensorRadioEspNow::onDataSent(const uint8_t* macAddr, esp_now_send_status_t status) {
  (void)macAddr;

  Serial.print("ESP-NOW send status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "SUCCESS" : "FAIL");
}